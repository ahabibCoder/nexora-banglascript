#pragma once
#include "common/Types.hpp"
#include <string>
#include <unordered_map>

namespace banglascript {

struct BuiltinDef {
    std::string name;
    int minArgs;
    int maxArgs;
    DataType returnType;
};

inline const std::unordered_map<std::string, BuiltinDef>& getBuiltinFunctions() {
    static const std::unordered_map<std::string, BuiltinDef> builtins = {
        // Math functions
        {"borgomul",      {"borgomul",      1, 1, DataType::Dosomik}},
        {"ghat",          {"ghat",          2, 2, DataType::Dosomik}},
        {"niche",         {"niche",         1, 1, DataType::Sonkha}},
        {"upore",         {"upore",         1, 1, DataType::Sonkha}},
        {"kache",         {"kache",         1, 1, DataType::Sonkha}},
        {"niratek",       {"niratek",       1, 1, DataType::Dosomik}},
        {"choto",         {"choto",         2, 2, DataType::Dosomik}},
        {"boro",          {"boro",          2, 2, DataType::Dosomik}},
        {"lotto",         {"lotto",         0, 0, DataType::Dosomik}},
        {"sin_kon",       {"sin_kon",       1, 1, DataType::Dosomik}},
        {"cos_kon",       {"cos_kon",       1, 1, DataType::Dosomik}},
        {"tan_kon",       {"tan_kon",       1, 1, DataType::Dosomik}},
        {"log_man",       {"log_man",       1, 1, DataType::Dosomik}},

        // String & Length functions
        {"dorghyo",       {"dorghyo",       1, 1, DataType::Sonkha}},
        {"kato",          {"kato",          1, 3, DataType::Bakya}},
        {"boroHater",     {"boroHater",     1, 1, DataType::Bakya}},
        {"chotoHater",    {"chotoHater",    1, 1, DataType::Bakya}},
        {"chhanto",       {"chhanto",       1, 1, DataType::Bakya}},
        {"chhanto_shuru", {"chhanto_shuru", 1, 1, DataType::Bakya}},
        {"chhanto_shesh", {"chhanto_shesh", 1, 1, DataType::Bakya}},
        {"khojo",         {"khojo",         2, 2, DataType::Sonkha}},
        {"shesh_khojo",   {"shesh_khojo",   2, 2, DataType::Sonkha}},
        {"angsho",        {"angsho",        2, 3, DataType::Bakya}},
        {"bodlo",         {"bodlo",         3, 3, DataType::Bakya}},
        {"ache_text",     {"ache_text",     2, 2, DataType::Sotti}},
        {"shuru_diye",    {"shuru_diye",    2, 2, DataType::Sotti}},
        {"shesh_diye",    {"shesh_diye",    2, 2, DataType::Sotti}},
        {"baro",          {"baro",          2, 2, DataType::Bakya}},
        {"okkhor",        {"okkhor",        2, 2, DataType::Bakya}},
        {"okkhor_code",   {"okkhor_code",   2, 2, DataType::Sonkha}},
        {"tulona_text",   {"tulona_text",   2, 2, DataType::Sonkha}},

        // Type Conversion & Utility
        {"lipi",             {"lipi",             1, 1, DataType::Bakya}},
        {"purno_sonkhya",    {"purno_sonkhya",    1, 1, DataType::Sonkha}},
        {"doshomik_sonkhya", {"doshomik_sonkhya", 1, 1, DataType::Dosomik}},
        {"dhoron",           {"dhoron",           1, 1, DataType::Bakya}},
        {"bondho_program",   {"bondho_program",   0, 1, DataType::Shunno}},

        // File I/O (Cross-platform Windows & Linux)
        {"poro",          {"poro",          1, 1, DataType::Bakya}},
        {"lekho",         {"lekho",         2, 2, DataType::Sotti}},
        {"joro_lekho",    {"joro_lekho",    2, 2, DataType::Sotti}},
        {"ache_ki",       {"ache_ki",       1, 1, DataType::Sotti}},
        {"file_akar",     {"file_akar",     1, 1, DataType::Sonkha}},
        {"folder_banao",  {"folder_banao",  1, 1, DataType::Sotti}},
        {"muke_felo",     {"muke_felo",     1, 1, DataType::Sotti}},
        {"file_rename",   {"file_rename",   2, 2, DataType::Sotti}},
        {"kaj_directory", {"kaj_directory", 0, 0, DataType::Bakya}},

        // Time & System (Cross-platform Windows & Linux)
        {"somoy",         {"somoy",         0, 0, DataType::Sonkha}},
        {"tarikh_ekhon",  {"tarikh_ekhon",  0, 0, DataType::Sonkha}},
        {"shomoy_ekhon",  {"shomoy_ekhon",  0, 0, DataType::Sonkha}},
        {"process_ghum",  {"process_ghum",  1, 1, DataType::Shunno}},
        {"os_naam",       {"os_naam",       0, 0, DataType::Bakya}},
        {"bibhag",        {"bibhag",        0, 0, DataType::Bakya}},
        {"cpu_sonkha",    {"cpu_sonkha",    0, 0, DataType::Sonkha}},
        {"poribesh",      {"poribesh",      1, 1, DataType::Bakya}},
        {"chalan",        {"chalan",        1, 1, DataType::Sonkha}}
    };
    return builtins;
}

} // namespace banglascript
