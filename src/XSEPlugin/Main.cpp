/*
 * Mod Function Menu - 1.7.104 port
 * Copyright (c) 2024 ccld (Mod Function Menu, the original; MIT licence, see LICENSE)
 * Copyright (C) 2026 Dopem (the 1.7.104 port changes)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program (COPYING).  If not, see <https://www.gnu.org/licenses/>.
 *
 * Source: https://github.com/Dopem00/ModFunctionMenu (branch port-1.7.104)
 */

#include <spdlog/sinks/basic_file_sink.h>

#include <XSEPlugin/Base/Configuration.h>
#include <XSEPlugin/Base/Translation.h>
#include <XSEPlugin/Core.h>
#include <XSEPlugin/Hooks.h>
#include <XSEPlugin/ImGui/Renderer.h>
#include <XSEPlugin/Util/Win.h>

namespace
{
    void InitLogger()
    {
        spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] %v");
        ReconfigureLogger(""sv);

        auto path = SKSE::log::log_directory();
        if (!path) {
            SKSE::stl::report_and_fail("Failed to find SKSE logging directory."sv);
        }
        *path /= SKSE::PluginDeclaration::GetSingleton()->GetName();
        *path += L".log"sv;

        auto logger = spdlog::basic_logger_mt("Global", PathToStr(*path), true);
        spdlog::set_default_logger(std::move(logger));
    }

    void OnMessage(SKSE::MessagingInterface::Message* a_message)
    {
        switch (a_message->type) {
        case SKSE::MessagingInterface::kPostLoad:
            {
                std::thread t{ []() { (void)Datastore::GetSingleton(); } };
                t.detach();
            }
            break;
        case SKSE::MessagingInterface::kPostPostLoad:
            ProcessInputQueueHook::Install();
            break;
        default:
            break;
        }
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
    InitLogger();

    if (auto osVersion = Win::OsVersion::Get()) {
        SKSE::log::info("OS Version: {}", osVersion->string("."sv));
    } else {
        SKSE::log::info("OS Version: Unknown");
    }
    SKSE::log::info("Game Version: {}", a_skse->RuntimeVersion().string("."sv));
#ifdef _DEBUG
    SKSE::log::debug("Base Address: 0x{:016X}", REL::Module::get().base());
#endif

    auto plugin = SKSE::PluginDeclaration::GetSingleton();
    SKSE::log::info("{} {} is loading...", plugin->GetName(), plugin->GetVersion().string("."sv));

    // CommonLibVR 12.1: keep the logger set up above (default .log = true would reopen and truncate it).
    SKSE::Init(a_skse, { .log = false });
    // CommonLibVR 12.1 allocates the trampoline only once (std::call_once), so the 14 bytes each CallHook asks for
    // covered only the first hook and the second write_call failed ("Failed to handle allocation request").
    // Reserve room for all three hooks (3 x 14) here, before any Install(); their later AllocTrampoline(14) is a no-op.
    SKSE::AllocTrampoline(64);
    SKSE::log::info("1.7.104 port (CommonLibVR 12.1, Address Library v5)");
    {
        std::scoped_lock lock{ Configuration::Mutex(), Translation::Mutex() };

        Configuration::Init();
        Translation::Init();

        ReconfigureLogger(Configuration::GetSingleton()->general.sLogLevel);

        Configuration::IncrementVersion();
        Translation::IncrementVersion();
    }
    ImGui::Renderer::Install();

    SKSE::GetMessagingInterface()->RegisterListener(OnMessage);

    SKSE::log::info("{} has finished loading.", plugin->GetName());
    return true;
}
