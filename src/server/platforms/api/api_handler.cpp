#include <std_include.hpp>

#include "endpoints/steam_openid.hpp"
#include "endpoints/steam_openid_url.hpp"
#include "endpoints/status.hpp"
#include "endpoints/delete_account.hpp"
#include "endpoints/get_ranking.hpp"
#include "endpoints/get_nuclear_list.hpp"
#include "utils/config.hpp"

#include "api_handler.hpp"

namespace emulator
{
	std::optional<std::string> api_endpoint::handle_command(const utils::request_params& params)
	{
		const auto result = this->handle_request(params);
		return result.dump();
	}

	api_handler::api_handler()
	{
		const auto enable = config::get<bool>("enable_web_api");
		if (!enable)
		{
			return;
		}

		this->set_content_type("application/json");
		this->register_handler<steam_openid>("steam_openid");
		this->register_handler<steam_openid_url>("steam_openid_url");
		this->register_handler<status>("status");
		this->register_handler<delete_account>("delete_account");
		this->register_handler<get_ranking>("get_ranking");
		this->register_handler<get_nuclear_list>("get_nuclear_list");
	}
}
