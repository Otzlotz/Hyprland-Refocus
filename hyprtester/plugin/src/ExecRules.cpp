#include <chrono>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

// expire rules without adding a production test API
#define private public
#include <src/desktop/rule/Engine.hpp>
#undef private

#include "ExecRules.hpp"
#include "globals.hpp"
#include <src/debug/log/Logger.hpp>
#include <src/helpers/time/Time.hpp>

extern "C" {
#include <lua.h>
#include <lauxlib.h>
}

namespace ExecRules {
    // moves the expiry of every pending exec rule into the past, keeping the rules registered
    static int luaExpire(lua_State* L) {
        int expired = 0;
        for (const auto& rule : Desktop::Rule::ruleEngine()->rules()) {
            if (!rule->isExecRule())
                continue;

            rule->m_execData.expiresAt = Time::steadyNow() - std::chrono::seconds(1);
            ++expired;
        }

        if (expired == 0)
            return luaL_error(L, "no pending exec rules");

        return 0;
    }

    void registerFunctions() {
        if (!HyprlandAPI::addLuaFunction(PHANDLE, "test", "expire_exec_rules", luaExpire))
            LOG(Log::ERR, "hyprtester plugin: failed to register hl.plugin.test.expire_exec_rules");
    }
}
