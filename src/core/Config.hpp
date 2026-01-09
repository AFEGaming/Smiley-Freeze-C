#pragma once
#include <string>
#include <vector>
#include <map>
#include <nlohmann/json.hpp>
#include <fstream>

struct Config {
    bool whitelist_enabled = true;
    std::vector<std::string> whitelist_exe = {"RobloxPlayerBeta.exe", "javaw.exe"};
    bool scan_enabled = true;
    double scan_interval = 5.0;
    bool toggle_mode = false;
    bool timeout_enabled = false;
    double timeout_seconds = 5.0;
    bool thread_mode = false;
    std::map<std::string, std::vector<uint32_t>> thread_targets;

    static Config Load(const std::string& filename) {
        Config c;
        std::ifstream f(filename);
        if (f.good()) {
            try {
                nlohmann::json j;
                f >> j;
                if (j.contains("whitelist_enabled")) c.whitelist_enabled = j["whitelist_enabled"];
                if (j.contains("whitelist_exe")) c.whitelist_exe = j["whitelist_exe"].get<std::vector<std::string>>();
                if (j.contains("scan_enabled")) c.scan_enabled = j["scan_enabled"];
                if (j.contains("scan_interval")) c.scan_interval = j["scan_interval"];
                if (j.contains("toggle_mode")) c.toggle_mode = j["toggle_mode"];
                if (j.contains("timeout_enabled")) c.timeout_enabled = j["timeout_enabled"];
                if (j.contains("timeout_seconds")) c.timeout_seconds = j["timeout_seconds"];
                if (j.contains("thread_mode")) c.thread_mode = j["thread_mode"];
                if (j.contains("thread_targets")) c.thread_targets = j["thread_targets"].get<std::map<std::string, std::vector<uint32_t>>>();
            } catch (...) {}
        }
        return c;
    }

    void Save(const std::string& filename) const {
        nlohmann::json j;
        j["whitelist_enabled"] = whitelist_enabled;
        j["whitelist_exe"] = whitelist_exe;
        j["scan_enabled"] = scan_enabled;
        j["scan_interval"] = scan_interval;
        j["toggle_mode"] = toggle_mode;
        j["timeout_enabled"] = timeout_enabled;
        j["timeout_seconds"] = timeout_seconds;
        j["thread_mode"] = thread_mode;
        j["thread_targets"] = thread_targets;
        
        std::ofstream f(filename);
        f << j.dump(4);
    }
};
