#pragma once

#include "../database.hpp"

namespace database::players
{
	std::uint32_t get_nat_type_id(const std::string& nat_type);
	std::string get_nat_type(const std::uint32_t nat_type_id);

	enum sneak_mode : std::uint32_t
	{
		mode_none = 0,
		mode_visit = 1,
		mode_sham = 2,
		mode_actual = 3,
		mode_invalid = 4,
		mode_count
	};

	enum sneak_status : std::uint32_t
	{
		status_none = 0,
		status_menu = 1,
		status_pre_game = 2,
		status_in_game = 3,
		status_count
	};

	sneak_mode get_sneak_mode_id(const std::string& mode);
	sneak_mode get_alt_sneak_mode(const sneak_mode mode);

	constexpr auto player_id_reserve_count = 1000ull;

	bool is_system_player_id(const std::uint64_t id);

#define IS_SYSTEM_PLAYER_ID(__id__) (__id__ < database::players::player_id_reserve_count)

	class player
	{
	public:
		DEFINE_FIELD(id, sqlpp::integer_unsigned);
		DEFINE_FIELD(account_id, sqlpp::integer_unsigned);
		DEFINE_FIELD(session_id, sqlpp::text);
		DEFINE_FIELD(login_password, sqlpp::text);
		DEFINE_FIELD(crypto_key, sqlpp::text);
		DEFINE_FIELD(smart_device_id, sqlpp::text);
		DEFINE_FIELD(currency, sqlpp::text);
		DEFINE_FIELD(last_update, sqlpp::time_point);
		DEFINE_FIELD(ex_ip, sqlpp::text);
		DEFINE_FIELD(ex_port, sqlpp::integer_unsigned);
		DEFINE_FIELD(in_ip, sqlpp::text);
		DEFINE_FIELD(in_port, sqlpp::integer_unsigned);
		DEFINE_FIELD(nat, sqlpp::integer_unsigned);
		DEFINE_FIELD(creation_time, sqlpp::time_point);
		DEFINE_FIELD(security_challenge, sqlpp::boolean);
		DEFINE_FIELD(current_lock, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_mode, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_fob, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_player, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_wormhole_player_id, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_defender_id, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_deploy_id, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_platform, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_status, sqlpp::integer_unsigned);
		DEFINE_FIELD(current_sneak_is_sneak, sqlpp::boolean);
		DEFINE_FIELD(current_sneak_start, sqlpp::time_point);
		DEFINE_FIELD(current_sneak_security_challenge, sqlpp::boolean);
		DEFINE_TABLE(players, 
			id_field_t, 
			account_id_field_t, 
			session_id_field_t,
			login_password_field_t, 
			crypto_key_field_t, 
			smart_device_id_field_t,
			currency_field_t, 
			last_update_field_t, 
			ex_ip_field_t, 
			ex_port_field_t,
			in_ip_field_t, 
			in_port_field_t, 
			nat_field_t, 
			creation_time_field_t,
			current_lock_field_t,
			security_challenge_field_t,
			current_sneak_mode_field_t, 
			current_sneak_fob_field_t,
			current_sneak_player_field_t,
			current_sneak_wormhole_player_id_field_t,
			current_sneak_defender_id_field_t,
			current_sneak_deploy_id_field_t,
			current_sneak_platform_field_t,
			current_sneak_status_field_t, 
			current_sneak_is_sneak_field_t,
			current_sneak_start_field_t, 
			current_sneak_security_challenge_field_t
		);

		inline static table_t table;

		player() = default;

		template <typename ...Args>
		player(const sqlpp::result_row_t<Args...>& row)
		{
			this->id_ = row.id;
			this->account_id_ = row.account_id;
			this->session_id_ = row.session_id;
			this->login_password_ = row.login_password;
			this->crypto_key_ = row.crypto_key;
			this->smart_device_id_ = row.smart_device_id;
			this->currency_ = row.currency;
			this->ex_ip_ = row.ex_ip;
			this->ex_port_ = static_cast<std::uint16_t>(row.ex_port);
			this->in_ip_ = row.in_ip;
			this->in_port_ = static_cast<std::uint16_t>(row.in_port);
			this->nat_ = static_cast<std::uint32_t>(row.nat);
			this->last_update_ = row.last_update.value().time_since_epoch();
			this->creation_time_ = row.creation_time.value().time_since_epoch();
			this->security_challenge_ = row.security_challenge;
		}

		std::uint64_t get_id() const
		{
			return this->id_;
		}

		std::uint64_t get_account_id() const
		{
			return this->account_id_;
		}

		bool is_real_player() const
		{
			return this->id_ >= player_id_reserve_count;
		}

		std::string get_login_password() const
		{
			return this->login_password_;
		}

		std::string get_crypto_key() const
		{
			return this->crypto_key_;
		}

		std::string get_smart_device_id() const
		{
			return this->smart_device_id_;
		}

		std::string get_currency() const
		{
			return this->currency_;
		}

		std::string get_ex_ip() const
		{
			return this->ex_ip_;
		}

		std::string get_in_ip() const
		{
			return this->in_ip_;
		}

		std::uint16_t get_ex_port() const
		{
			return this->ex_port_;
		}

		std::uint16_t get_in_port() const
		{
			return this->in_port_;
		}

		std::string get_nat() const
		{
			return get_nat_type(this->nat_);
		}

		std::chrono::microseconds get_last_update() const
		{
			return this->last_update_;
		}

		std::chrono::microseconds get_creation_time() const
		{
			return this->creation_time_;
		}

		int is_security_challenge_enabled() const
		{
			return static_cast<int>(this->security_challenge_);
		}

		std::string get_session_id() const
		{
			return this->session_id_;
		}

		void set_session_id(const std::string& session_id)
		{
			this->session_id_ = session_id;
		}

		std::string get_name() const
		{
			return std::format("{}_player01", this->get_account_id());
		}

		bool is_session_expired() const;

	private:
		std::uint64_t id_;
		std::uint64_t account_id_;

		std::string session_id_;
		std::string login_password_;
		std::string crypto_key_;
		std::string smart_device_id_;
		std::string currency_;

		std::string ex_ip_;
		std::string in_ip_;

		std::uint32_t nat_;

		std::uint16_t ex_port_;
		std::uint16_t in_port_;

		std::chrono::microseconds last_update_;
		std::chrono::microseconds creation_time_;

		bool security_challenge_;

	};

	class sneak_info
	{
	public:
		template <typename ...Args>
		sneak_info(const sqlpp::result_row_t<Args...>& row)
		{
			this->mode_ = static_cast<std::uint32_t>(row.current_sneak_mode);
			this->status_ = static_cast<std::uint32_t>(row.current_sneak_status);
			this->player_id_ = row.id;
			this->fob_id_ = row.current_sneak_fob;
			this->owner_id_ = row.current_sneak_player;
			this->wormhole_player_id_ = row.current_sneak_wormhole_player_id;
			this->defender_id_ = row.current_sneak_defender_id;
			this->deploy_id_ = row.current_sneak_deploy_id;
			this->platform_ = static_cast<std::uint32_t>(row.current_sneak_platform);
			this->is_sneak_ = row.current_sneak_is_sneak;
			this->start_time_ = std::chrono::duration_cast<std::chrono::seconds>(row.current_sneak_start.value().time_since_epoch());
			this->is_security_challenge_ = row.current_sneak_security_challenge;
		}

		std::uint32_t get_cluster() const;
		bool is_sneak() const;
		bool is_security_challenge() const;
		std::int32_t get_game_sneak_mode() const;

		GET_FIELD_H(std::uint32_t, mode);
		GET_FIELD_H(std::uint32_t, status);
		GET_FIELD_H(std::uint64_t, player_id);
		GET_FIELD_H(std::uint64_t, fob_id);
		GET_FIELD_H(std::uint64_t, owner_id);
		GET_FIELD_H(std::uint64_t, wormhole_player_id);
		GET_FIELD_H(std::uint64_t, defender_id);
		GET_FIELD_H(std::uint64_t, deploy_id);
		GET_FIELD_H(std::uint32_t, platform);
		GET_FIELD_H(std::chrono::seconds, start_time);

	private:
		bool is_security_challenge_{};
		bool is_sneak_{};

	};

	std::optional<player> find(const std::uint64_t id);
	bool exists(const std::uint64_t id);
	std::optional<player> find_from_account(const std::uint64_t id);
	std::optional<player> find_by_session_id(const std::string session_id, bool use_timeout = true, bool* is_expired = nullptr);

	player find_or_insert(const std::uint64_t account_id);
	player create_system_player(const std::uint64_t id);

	std::string generate_login_password(const std::uint64_t account_id);
	std::string generate_session_id(const std::uint64_t account_id);
	std::string generate_crypto_key(const std::uint64_t account_id);

	bool update_session(const player& player);

	void set_ip_and_port(const std::uint64_t player_id, const std::string& ex_ip, const std::uint16_t ex_port,
		const std::string& in_ip, const std::uint16_t in_port, const std::string& nat_type);

	std::vector<player> get_player_list(const std::uint32_t limit = 10);

	void abort_mother_base(const std::uint64_t player_id);

	bool set_active_sneak(const std::uint64_t player_id, const std::uint64_t fob_id, const std::uint64_t owner_id, const std::uint64_t wormhole_player_id,
		const std::uint32_t platform, const std::uint32_t mode, const std::uint32_t status, bool is_sneak,
		bool is_security_challenge, const bool with_lock = true);

	std::optional<sneak_info> find_active_sneak(const std::uint64_t owner_id, const std::uint32_t mode,
		const std::uint32_t alt_mode = mode_invalid, bool is_sneak = true, bool in_game_only = false);
	std::optional<sneak_info> find_active_sneak(const std::uint64_t owner_id, bool is_sneak = true, bool in_game_only = false);
	std::optional<sneak_info> find_active_sneak_to_supporting(const std::uint64_t player_id, bool is_sneak = true, bool in_game_only = false);
	std::optional<sneak_info> find_active_sneak_from_player(const std::uint64_t player_id);
	std::optional<sneak_info> get_active_sneak(const std::uint64_t fob_id);
	void set_active_sneak_defender(const std::uint64_t attacker_id, const std::uint64_t defender_id);
	void set_active_sneak_deploy(const std::uint64_t attacker_id, const std::uint64_t deploy_id);

	bool set_security_challenge(const std::uint64_t player_id, bool enabled);

	std::vector<player> find_with_security_challenge(const std::uint32_t limit);

	std::uint64_t get_player_count();
	std::uint64_t get_online_player_count();
	std::uint64_t get_online_player_count(const std::chrono::milliseconds within);

	std::vector<std::uint64_t> get_account_id_list(const std::uint32_t limit, const std::uint32_t offset);

	void disable_all_security_challenges();
	void delete_player_data(const std::uint64_t player_id);
}
