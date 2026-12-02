#include <std_include.hpp>
#include "loader/component_loader.hpp"

#include "player_names.hpp"
#include "command.hpp"
#include "../server.hpp"

#include "database/models/players.hpp"

#include <utils/io.hpp>
#include <utils/string.hpp>
#include <utils/http.hpp>

struct steam_id_response_t
{
	struct response_t
	{
		struct player_t
		{
			std::string steamid;
			std::string personaname;
		};

		std::vector<player_t> players;
	};

	response_t response;

	bool parse(nlohmann::json& data)
	{
		if (!data.is_object())
		{
			return false;
		}

		auto& response_j = data["response"];
		if (!response_j.is_object())
		{
			return false;
		}

		auto& players_j = response_j["players"];
		if (!players_j.is_array())
		{
			return false;
		}

		for (auto i = 0ull; i < players_j.size(); i++)
		{
			auto& player_j = players_j[i];
			if (!player_j.is_object())
			{
				return false;
			}

			auto& steamid_j = player_j["steamid"];
			auto& personaname_j = player_j["personaname"];

			if (!steamid_j.is_string() || !personaname_j.is_string())
			{
				return false;
			}

			response_t::player_t player{};
			player.steamid = steamid_j.get<std::string>();
			player.personaname = personaname_j.get<std::string>();
			this->response.players.emplace_back(player);
		}

		return true;
	}
};

namespace player_names
{
	namespace
	{
		constexpr const auto account_id_limit = 100u;

		struct player_name_t
		{
			std::uint64_t account_id;
			std::string name;
			std::chrono::system_clock::time_point last_update;
		};
		
		struct state_t
		{
			std::unordered_map<std::uint64_t, player_name_t> player_list;
		};

		struct
		{
			utils::concurrency::container<state_t> state;
			std::thread thread;
			std::atomic_bool killed;
			std::size_t error_count;
			std::uint32_t offset;
		} runner{};

		const std::string& get_steam_api_key()
		{
			static const auto key = config::get<std::string>("steam_api_key");
			return key;
		}

		void run_update()
		{
			const auto current_list = runner.state.access<std::unordered_map<std::uint64_t, player_name_t>>([&](state_t& state)
			{
				return state.player_list;
			});

			const auto account_id_list = database::players::get_account_id_list(account_id_limit, runner.offset);
			if (static_cast<std::uint32_t>(account_id_list.size()) < account_id_limit)
			{
				runner.offset = 0;
			}
			else
			{
				runner.offset += account_id_limit;
			}

			std::vector<std::uint64_t> to_update_list;
			const auto now = std::chrono::system_clock::now();
			for (auto& entry : account_id_list)
			{
				if (entry == 0)
				{
					continue;
				}

				const auto iter = current_list.find(entry);
				if (iter == current_list.end() || (iter->second.name.empty() || (now - iter->second.last_update) > 1h))
				{
					to_update_list.emplace_back(entry);
				}

				if (static_cast<std::uint32_t>(to_update_list.size()) > account_id_limit)
				{
					break;
				}
			}

			if (to_update_list.empty())
			{
				return;
			}

			std::string steam_id_list;
			for (const auto& steam_id : to_update_list)
			{
				steam_id_list.append(std::format("{},", steam_id));
			}

			constexpr const auto url = "https://api.steampowered.com/ISteamUser/GetPlayerSummaries/v0002/?key={}&steamids={}";
			const auto formatted = std::format(url, get_steam_api_key(), steam_id_list);
			const auto data = utils::http::get_data(formatted);

			if (!data.has_value())
			{
				console::error("[player names] error: %i\n", runner.error_count);
				runner.error_count++;
				return;
			}

			steam_id_response_t response{};
			auto json_data = nlohmann::json::parse(data.value(), nullptr, false);
			if (!response.parse(json_data))
			{
				console::error("[player names] parse error: %i\n", runner.error_count);
				runner.error_count++;
				return;
			}

			runner.error_count = 0;

			const auto now2 = std::chrono::system_clock::now();
			runner.state.access([&](state_t& state)
			{
				for (auto& entry : response.response.players)
				{
					const auto steam_id = std::strtoull(entry.steamid.data(), nullptr, 0);
					auto& player = state.player_list[steam_id];
					player.last_update = now2;
					player.name = entry.personaname;
				}
			});
		}
	}

	std::string get(const std::uint64_t account_id)
	{
		return runner.state.access<std::string>([&](state_t& state)
			-> std::string
		{
			const auto iter = state.player_list.find(account_id);
			if (iter == state.player_list.end())
			{
				return "[unknown]";
			}

			return iter->second.name;
		});
	}

	class component final : public component_interface
	{
	public:
		void post_start() override
		{
			if (get_steam_api_key().empty())
			{
				return;
			}

			runner.thread = std::thread([]
			{
				while (!runner.killed)
				{
					run_update();
					std::this_thread::sleep_for(500ms * std::min(std::size_t(10u), runner.error_count + 1));
				}
			});
		}

		void pre_destroy() override
		{
			runner.killed = true;
			if (runner.thread.joinable())
			{
				runner.thread.join();
			}
		}
	};
}

REGISTER_COMPONENT(player_names::component)
