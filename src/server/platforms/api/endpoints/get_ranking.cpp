#include <std_include.hpp>

#include "component/player_names.hpp"

#include "get_ranking.hpp"
#include "database/models/players.hpp"
#include "database/models/event_rankings.hpp"
#include "database/models/fob_events.hpp"

namespace emulator
{
	nlohmann::json get_ranking::handle_request(const utils::request_params& params)
	{
		nlohmann::json result;

		const auto event_id_opt = params.query.get_uint("id");
		const auto limit_opt = params.query.get_uint("num");
		const auto index_opt = params.query.get_uint("index");
		const auto get_type_opt = params.query.get("get_type");
		const auto account_id_opt = params.query.get_uint64("account_id");

		const auto event_id = static_cast<std::uint8_t>(event_id_opt.value_or(0u));
		const auto index = index_opt.value_or(0u);
		const auto num = std::min(limit_opt.value_or(10u), 100u);

		const auto lookup_type_opt = database::event_rankings::get_lookup_type_from_name(get_type_opt.value_or("BEST"));
		auto lookup_type = lookup_type_opt.value_or(database::event_rankings::lookup_best);

		auto& entries_j = result["ranking_list"];
		entries_j = nlohmann::json::array();
		auto offset = 0ull;

		if (!get_type_opt.has_value() && account_id_opt.has_value())
		{
			lookup_type = database::event_rankings::lookup_around;
		}

		switch (lookup_type)
		{
		case database::event_rankings::lookup_best:
		{
			offset = index;
			break;
		}
		case database::event_rankings::lookup_around:
		{
			const auto player = database::players::find_from_account(account_id_opt.value_or(0ull));
			if (player.has_value())
			{
				const auto entry = database::event_rankings::get_player_entry(player->get_id(), event_id);
				if (entry.has_value())
				{
					offset = entry->get_rank_number() - (entry->get_rank_number() % num);
				}
			}

			break;
		}
		case database::event_rankings::lookup_grade:
		{
			const auto league = event_id >= database::event_rankings::league_event_start && event_id <= database::event_rankings::league_event_end;
			const auto grade = database::event_rankings::snap_grade(static_cast<std::uint32_t>(index), event_id, league);
			const auto idx = database::event_rankings::get_grade_offset(grade, event_id, league);
			if (idx.has_value())
			{
				offset = idx.value();
			}

			break;
		}
		}

		if (offset > 0)
		{
			offset -= 1;
		}

		const auto entries = database::event_rankings::get_entries(event_id, offset, num);
		for (auto i = 0ull; i < entries.size(); i++)
		{
			const auto& entry = entries[i];
			auto& entry_j = entries_j[i];

			entry_j["disp_rank"] = entry.get_rank();
			entry_j["rank"] = entry.get_rank_number();
			entry_j["fob_grade"] = entry.get_fob_grade();
			entry_j["league_grade"] = entry.get_league_grade();
			entry_j["score"] = entry.get_value();
			entry_j["is_grade_top"] = entry.get_rank_number() == 1;

			auto& player_info_j = entry_j["player_info"];
			player_info_j["xuid"] = entry.get_account_id();
			player_info_j["steamid"] = std::to_string(entry.get_account_id());
			player_info_j["player_name"] = player_names::get(entry.get_account_id());
		}

		const auto fob_event = database::fob_events::get_current_event();
		const auto is_periodic = database::event_rankings::is_periodic_event(event_id);

		result["is_periodic"] = is_periodic;

		if (is_periodic && fob_event.has_value())
		{
			result["start_date"] = fob_event->get_start_date().count();
			result["end_date"] = fob_event->get_end_date().count();
		}
		else
		{
			result["start_date"] = 0;
			result["end_date"] = 0;
		}

		result["is_valid"] = event_id < database::event_rankings::event_count;
		result["update_date"] = database::event_rankings::get_last_update(event_id).count();

		return result;
	}
}
