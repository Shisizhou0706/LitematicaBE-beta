#include "LitematicaBE/mapping/PlacementMaterial.h"

#include "mc/world/item/Item.h"
#include "mc/world/item/ItemStackBase.h"
#include "mc/world/level/block/Block.h"
#include "mc/world/level/block/BlockType.h"

namespace litematicabe::mapping {

bool matchesPlacementItem(::ItemStackBase const& stack, ::BlockType const& target) {
    if (stack.isNull() || stack.mCount == 0) return false;
    if (stack.mBlock != nullptr && &stack.mBlock->getBlockType() == &target) return true;
    auto const* item = stack.mItem.get();
    return item != nullptr && (item->mBlockType == &target
        || matchesPlacementItemName(stack.getTypeName(), target.getTypeName()));
}

bool samePlacementMaterial(::BlockType const& incoming, ::BlockType const& target) {
    return &incoming == &target || placementItemName(incoming.getTypeName()) == placementItemName(target.getTypeName());
}

} // namespace litematicabe::mapping
