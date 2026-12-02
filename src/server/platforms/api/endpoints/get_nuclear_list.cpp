#include <std_include.hpp>

#include "component/player_names.hpp"

#include "get_nuclear_list.hpp"
#include "database/models/players.hpp"
#include "database/models/player_data.hpp"
#include "database/models/variables.hpp"

namespace emulator
{
	nlohmann::json get_nuclear_list::handle_request(const utils::request_params& params)
	{
		nlohmann::json result;

		const auto limit_opt = params.query.get_uint("num");
		const auto index_opt = params.query.get_uint("index");

		const auto index = index_opt.value_or(0u);
		const auto num = std::min(limit_opt.value_or(10u), 100u);

		const auto entries = database::player_data::find_all_with_nukes(num, index);

		auto& entries_j = result["player_list"];
		entries_j = nlohmann::json::array();

		for (auto i = 0ull; i < entries.size(); i++)
		{
			const auto& entry = entries[i];
			auto& entry_j = entries_j[i];

			entry_j["nuclear"] = entry.second;

			auto& player_info_j = entry_j["player_info"];
			player_info_j["xuid"] = entry.first.get_account_id();
			player_info_j["steamid"] = std::to_string(entry.first.get_account_id());
			player_info_j["player_name"] = player_names::get(entry.first.get_account_id());
		}

		result["total"] = database::player_data::get_nuke_count();

		return result;
	}
}
