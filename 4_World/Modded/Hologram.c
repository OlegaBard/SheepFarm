modded class Hologram
{
	override string ProjectionBasedOnParent()
	{
		ItemBase item_in_hands = ItemBase.Cast(m_Player.GetHumanInventory().GetEntityInHands());	
		
		if (item_in_hands.IsInherited(BBPChickenCoopKit))
			return "BBPChickenCoop";
		
		if (item_in_hands.IsInherited(BBPChickenSackBase))
			return "BBP_Chicken_Hologram";

        if (item_in_hands.IsInherited(BBP_PigPenKit))
			return "BBP_PigPen";

        if (item_in_hands.IsInherited(BBP_PigSack))
			return "BBP_Pig_Hologram";
		
		if (item_in_hands.IsInherited(BBP_Chicken_FenceKit))
			return "BBP_Chicken_Fence";
		
		if (item_in_hands.IsInherited(BBP_Chicken_GateKit))
			return "BBP_Chicken_Gate";

		return super.ProjectionBasedOnParent();
	}
	
    void EvaluateCollision(ItemBase action_item = null)
    {
		if (m_Projection.IsInherited(BBPChickenCoopKit))
        {
            SetIsColliding(false);
            return;
        }

        if (m_Projection.IsInherited(BBP_PigPenKit))
        {
            SetIsColliding(false);
            return;
        }
		
		if (m_Projection.IsInherited(BBPChickenSackBase))
        {
            SetIsColliding(false);
            return;
        }

        if (m_Projection.IsInherited(BBP_PigSack))
        {
            SetIsColliding(false);
            return;
        }
		
		if (m_Projection.IsInherited(BBP_Chicken_FenceKit))
        {
            SetIsColliding(false);
            return;
        }
		
		if (m_Projection.IsInherited(BBP_Chicken_GateKit))
        {
            SetIsColliding(false);
            return;
        }

        if (m_Projection.IsInherited(BBP_Chicken_Hologram) || m_Projection.IsInherited(BBP_Pig_Hologram))
        {
            SetIsColliding(false);
            return;
        }

        super.EvaluateCollision(action_item);
    }
}
