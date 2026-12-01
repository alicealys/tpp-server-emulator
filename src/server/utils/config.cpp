#include <std_include.hpp>

#include "config.hpp"
#include "database/auth.hpp"

#include <utils/io.hpp>
#include <utils/flags.hpp>

namespace config
{
	namespace
	{
		struct field_definition_t
		{
			field_type type;
			field_value default_value;
			std::optional<validate_callback_t> validate_value = {};
		};

		template <typename... Args>
		std::pair<std::string, field_definition_t> define_field(const std::string& name, Args&&... args)
		{
			return std::make_pair(name, field_definition_t{std::forward<Args>(args)...});
		}

		std::unordered_map<std::string, field_definition_t> field_definitions =
		{
			{define_field("base_url", field_type::string, "http://localhost:80")},
			{define_field("https_port", field_type::number_unsigned, 443)},
			{define_field("http_port", field_type::number_unsigned, 80)},
			{define_field("database_type", field_type::string, "sqlite3")},
			{define_field("database_user", field_type::string, "root")},
			{define_field("database_password", field_type::string, "root")},
			{define_field("database_host", field_type::string, "127.0.0.1")},
			{define_field("database_port", field_type::number_unsigned, 3306)},
			{define_field("database_name", field_type::string, "mgstpp")},
			{define_field("auth_mode", field_type::string, "offline", auth::validate_auth_mode)},
			{define_field("cert_file", field_type::string, "")},
			{define_field("key_file", field_type::string, "")},
			{define_field("use_tmp_folder", field_type::boolean, true)},
			{define_field("use_lua_scripts", field_type::boolean, true)},
			{define_field("http_client_ip_header", field_type::string, "")},
			{define_field("enable_web_api", field_type::boolean, true)},
			{define_field("steam_public_key", field_type::string, auth::get_default_steam_public_key())},
			{define_field("max_worker_threads", field_type::number_unsigned, 100)},
			{define_field("max_database_connections", field_type::number_unsigned, 100)},
			{define_field("steam_api_key", field_type::string, "")},
		};

		std::string get_config_file_path()
		{
			const auto config_flag = utils::flags::get_flag("config");
			return config_flag.value_or("config.json");
		}
	}

	std::optional<nlohmann::json> get_value(const std::string& key)
	{
		const auto cfg = read_config();
		if (!cfg.is_object())
		{
			return {};
		}

		const auto nodes = utils::string::split(key, '.');
		auto obj = &cfg;
		for (auto i = 0ull; i < nodes.size(); i++)
		{
			const auto& node = nodes[i];
			if (!obj->contains(nodes[i]))
			{
				return {};
			}

			obj = &obj->at(node);
		}

		return {*obj};
	}

	nlohmann::json validate_config_field(const std::string& key, const nlohmann::json& value)
	{
		const auto iter = field_definitions.find(key);
		if (iter == field_definitions.end())
		{
			return value;
		}

		if (value.type() != iter->second.type)
		{
			return iter->second.default_value;
		}

		if (iter->second.validate_value.has_value())
		{
			const auto& validate_value = iter->second.validate_value.value();
			if (!validate_value(value))
			{
				iter->second.default_value;
			}
		}

		return value;
	}

	std::optional<nlohmann::json> get_default_value(const std::string& key)
	{
		const auto iter = field_definitions.find(key);
		if (iter == field_definitions.end())
		{
			return {};
		}

		return {iter->second.default_value};
	}

	nlohmann::json get_raw(const std::string& key)
	{
		const auto cfg = read_config();
		if (!cfg.is_object() || !cfg.contains(key))
		{
			const auto default_value = get_default_value(key);
			if (default_value.has_value())
			{
				return default_value.value();
			}

			return {};
		}

		return validate_config_field(key, cfg[key]);
	}

	nlohmann::json read_config()
	{
		const auto path = get_config_file_path();
		if (!utils::io::file_exists(path))
		{
			return {};
		}

		try
		{
			const auto data = utils::io::read_file(path);
			return nlohmann::json::parse(data);
		}
		catch (const std::exception& e)
		{
			console::error("Failed to parse config file: %s\n", e.what());
		}

		return {};
	}
}
