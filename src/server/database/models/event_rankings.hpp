#pragma once

#include "../database.hpp"

#include "player_data.hpp"

namespace database::event_rankings
{
	enum event_class
	{
		class_fob,
		class_fob_event,
		class_league,
		class_league_event
	};

	enum event_type : std::uint8_t
	{
		fob_event_start = 0,
		ep_earned = 0,
		most_ep_in_mission = 1,
		cores_reached_defender = 2,
		cores_reached_no_defender = 3,
		damage_defender = 4,
		materials_stolen = 5,
		total_stealth = 6,
		security_guards_neutralized = 7,
		defense_deployments = 8,
		defense_deployments_support = 9,
		defense_deployments_support_received = 10,
		defender_neutralized_intruder = 11,
		successful_defenses = 12,
		times_neutralized_by_intruder = 13,
		fob_event_ranking = 14,
		fob_event_end = 14,
		fob_event_count = fob_event_end - fob_event_start + 1,

		league_event_start = 15,
		league_point_total = 15,
		league_offsensive_boost = 16,
		league_defensive_boost = 17,
		league_grade_boost = 18,
		league_security_boost = 19,
		league_vehicles = 20,
		league_fight_vehicles = 21,
		league_walker_gears = 22,
		league_emplacements = 23,
		league_wins = 24,
		league_pf_points_exchange = 25,
		league_dispatch_mission_wins = 26,
		league_event_end = 26,
		league_event_count = league_event_end - league_event_start + 1,

		event_total_start = 27,
		most_ep_in_mission_total = 27,
		cores_reached_defender_total = 28,
		cores_reached_no_defender_total = 29,
		damage_defender_total = 30,
		materials_stolen_total = 31,
		total_stealth_total = 32,
		defense_deployments_total = 33,
		defense_deployments_support_total = 34,
		defense_deployments_support_received_total = 35,
		defender_neutralized_intruder_total = 36,
		successful_defenses_total = 37,
		times_neutralized_by_intruder_total = 38,
		nuclear_destruct_total = 39,
		event_total_end = 39,
		event_total_count = event_total_end - event_total_start + 1,

		event_count = fob_event_count + league_event_count + event_total_count,
		event_invalid = 0xFF,
	};

	enum event_ranking_lookup_type
	{
		lookup_best,  // best global
		lookup_around, // around your placement
		lookup_grade
	};

	enum event_ranking_type
	{
		event_type_sneak,		// all time
		event_type_sneak_event // within period
	};

	bool is_periodic_event(const std::uint32_t event_id);

	std::optional<event_ranking_lookup_type> get_lookup_type_from_name(const std::string& name);
	std::optional<std::uint8_t> get_event_type_from_id(const std::uint8_t id, const std::string& type);

	enum nameplate_target_type_t
	{
		nameplate_target_value = 0,
		nameplate_target_rank = 1,
		nameplate_target_rank_number = 2,
	};

	struct nameplate_info_t
	{
		struct target_t
		{
			std::uint8_t type;
			std::uint8_t event;
			std::int32_t min;
			std::int32_t max;
		};

		std::uint32_t id;
		target_t target;
	};

	const std::vector<nameplate_info_t>& get_nameplate_info_list();

	class nameplate_entitlement_list : public std::vector<bool>
	{
	public:
		nameplate_entitlement_list();
		bool has_nameplate(const std::uint32_t id) const;
	};

	class event_ranking
	{
	public:
		DEFINE_FIELD(id, sqlpp::integer_unsigned);
		DEFINE_FIELD(player_id, sqlpp::integer_unsigned);
		DEFINE_FIELD(event_id, sqlpp::integer_unsigned);
		DEFINE_FIELD(player_rank, sqlpp::integer_unsigned);
		DEFINE_FIELD(player_rank_number, sqlpp::integer_unsigned);
		DEFINE_FIELD(value, sqlpp::integer);
		DEFINE_TABLE(event_rankings, id_field_t, player_id_field_t, event_id_field_t, player_rank_field_t, player_rank_number_field_t, value_field_t);

		inline static table_t table;

		template <typename ...Args>
		event_ranking(const sqlpp::result_row_t<Args...>& row)
		{
			this->id_ = row.id;
			this->player_id_ = row.player_id;
			this->event_id_ = static_cast<std::uint32_t>(row.event_id);
			this->rank_ = row.player_rank;
			this->rank_number_ = row.player_rank_number;
			this->value_ = static_cast<std::uint32_t>(row.value);
		}

		void set_league_grade(const std::uint32_t grade)
		{
			this->league_grade_ = grade;
		}

		void set_fob_grade(const std::uint32_t grade)
		{
			this->fob_grade_ = grade;
		}

		void set_account_id(const std::uint64_t account_id)
		{
			this->account_id_ = account_id;
		}

		GET_FIELD_H(std::uint64_t, id);
		GET_FIELD_H(std::uint64_t, player_id);
		GET_FIELD_H(std::uint32_t, event_id);
		GET_FIELD_H(std::uint64_t, rank);
		GET_FIELD_H(std::uint64_t, rank_number);
		GET_FIELD_H(std::int32_t, value);
		GET_FIELD_H(std::uint32_t, fob_grade);
		GET_FIELD_H(std::uint32_t, league_grade);
		GET_FIELD_H(std::uint64_t, account_id);
	};

	void create_entries(const std::uint64_t player_id);

	bool set_event_value(const std::uint64_t player_id, const std::uint8_t event_id, const std::int32_t value);
	bool increment_event_value(const std::uint64_t player_id, const std::uint8_t event_id, const std::int32_t count);
	bool set_value_if_bigger(const std::uint64_t player_id, const std::uint8_t event_id, const std::int32_t value);

	std::optional<std::uint64_t> get_player_rank(const std::uint64_t player_id, const std::uint8_t event_id);
	std::int32_t get_entry_value(const std::uint64_t player_id, const std::uint8_t event_id);
	std::optional<event_ranking> get_player_entry(const std::uint64_t player_id, const std::uint8_t event_id);
	std::optional<std::uint64_t> get_grade_offset(const std::uint32_t grade, const std::uint8_t event_id, const bool league);
	std::uint32_t snap_grade(const std::uint32_t grade, const std::uint8_t event_id, const bool league);

	std::vector<event_ranking> get_entries(const std::uint8_t event_id, const std::uint64_t offset, const std::uint32_t num);

	void reset_periodic_values();
	void reset_values(const std::uint8_t event_id);

	void set_updated(const std::uint8_t event_id);
	std::chrono::seconds get_last_update(const std::uint8_t event_id);

	void update_league(database_t& db);
	void update_rankings(database_t& db, const std::uint8_t event_id);

	void delete_player_data(const std::uint64_t player_id);

	nameplate_entitlement_list get_nameplate_entitlement_list(const std::uint64_t player_id);
}
