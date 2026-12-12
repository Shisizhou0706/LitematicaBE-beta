#include "LitematicaBE/mapping/PlacementMaterial.h"
#include "LitematicaBE/mapping/RedstonePlacement.h"

#include <nlohmann/json.hpp>

#include <fstream>
#include <map>
#include <stdexcept>

namespace litematicabe::mapping {
namespace {

// 同名白名单表示为 ID 到自身的映射。透明比较避免搜索背包时构造临时字符串。
using Rules = std::map<std::string, std::string, std::less<>>;
Rules rules;

bool validId(std::string_view id) {
    auto const colon = id.find(':');
    return colon != id.npos && colon != 0 && colon + 1 < id.size()
        && id.find(':', colon + 1) == id.npos && id.find_first_of(" \t\r\n") == id.npos;
}

} // namespace

bool loadPlacementMaterials(std::filesystem::path const& file, std::string& error) {
    error.clear();
    try {
        std::ifstream input(file);
        if (!input) throw std::runtime_error("cannot open file");
        auto const root = nlohmann::json::parse(input);
        auto const& same = root.at("same_name_items");
        auto const& aliases = root.at("block_to_item");
        if (!same.is_array() || !aliases.is_object()) {
            throw std::runtime_error("expected same_name_items array and block_to_item object");
        }
        Rules next;
        auto add = [&](std::string const& block, std::string const& item) {
            if (!validId(block) || !validId(item) || redstonePlacementName(block) != block
                || !next.emplace(block, item).second) {
                throw std::runtime_error("invalid, noncanonical or conflicting rule: " + block + " -> " + item);
            }
        };
        for (auto const& value : same) {
            auto const& id = value.get_ref<std::string const&>();
            add(id, id);
        }
        for (auto const& [block, item] : aliases.items()) add(block, item.get_ref<std::string const&>());
        for (auto const& [block, item] : next) {
            auto const it = next.find(item);
            if (redstonePlacementName(item) != item || (it != next.end() && it->second != item)) {
                throw std::runtime_error("expected final item ID for " + block + ": " + item);
            }
        }
        rules.swap(next);
        return true;
    } catch (std::exception const& e) {
        error = e.what();
        return false;
    }
}

std::string_view placementItemName(std::string_view name) {
    name = redstonePlacementName(name);
    auto const it = rules.find(name);
    return it == rules.end() ? name : std::string_view{it->second};
}

bool matchesPlacementItemName(std::string_view item, std::string_view target) {
    auto const base = redstonePlacementName(target);
    auto const it = rules.find(base);
    if (it == rules.end()) return base != target && placementItemName(item) == base;
    if (it->second == target) return item == target;
    return placementItemName(item) == it->second;
}

} // namespace litematicabe::mapping
