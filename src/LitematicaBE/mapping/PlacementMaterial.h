#pragma once

#include <filesystem>
#include <string>
#include <string_view>

class BlockType;
class ItemStackBase;

namespace litematicabe::mapping {

// 仅在启用放置功能前加载。失败时保留上一次完整规则。
[[nodiscard]] bool loadPlacementMaterials(std::filesystem::path const& file, std::string& error);

// 返回值可能引用输入字符串或加载的规则，调用方不应长期保存。
[[nodiscard]] std::string_view placementItemName(std::string_view name);
[[nodiscard]] bool matchesPlacementItemName(std::string_view item, std::string_view target);
[[nodiscard]] bool matchesPlacementItem(::ItemStackBase const& stack, ::BlockType const& target);
[[nodiscard]] bool samePlacementMaterial(::BlockType const& incoming, ::BlockType const& target);

} // namespace litematicabe::mapping
