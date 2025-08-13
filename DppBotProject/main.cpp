#include <iostream>
#include <string>
#include <dpp/dpp.h>

#pragma comment(lib, "dpp.lib")

const std::string BOT_TOKEN = "MyToken";
const dpp::snowflake MY_GUILD_ID = 0;


int main()
{
	// 봇 클러스터 생성?
    dpp::cluster bot(BOT_TOKEN);

    bot.on_log(dpp::utility::cout_logger());

    bot.on_slashcommand([](const dpp::slashcommand_t& event) {
        if (event.command.get_command_name() == "ping") {
            event.reply("Pong!");
        }
        });

    bot.on_ready([&bot](const dpp::ready_t& event) {
        if (dpp::run_once<struct register_bot_commands>()) {
            bot.global_command_create(dpp::slashcommand("ping", "Ping pong!", bot.me.id));
        }
        });


    bot.start(dpp::st_wait);

	return 0;
}