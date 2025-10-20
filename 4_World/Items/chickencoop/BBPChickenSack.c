class BBPChickenSackBase extends ItemBase
{
	protected Object								BBPBurlapSack;
	protected Object								BBPChickenCoopKitChicken;
	protected bool									m_CanSpawnSack = true;
	
	void BBPChickenSackBase()
	{
		RegisterNetSyncVariableBool("m_IsSoundSynchRemote");
	}

	override bool IsAnimalSack()
	{
		return true;
	}

	bool CanSpawnSack()
	{
		return m_CanSpawnSack;
	}

	void NoSpawnSack()
	{
		m_CanSpawnSack = false;
	}
	
	override void EEInit()
	{
		super.EEInit();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		//if ( !parent.IsPlayer() && !BBPBurlapSack )
		GameInventory GI = this.GetInventory();
		if ( !GI.IsInCargo() && !BBPBurlapSack && CanSpawnSack() )
		{
			//InventoryLocation src = new InventoryLocation;
			//if (GI.GetCurrentInventoryLocation(src))
			//{
			//	if (src.GetType() != InventoryLocationType.HANDS)
			//	{
					ItemBase BBPBurlapSack = ItemBase.Cast(GetGame().CreateObjectEx("BurlapSack", this.GetPosition(), ECE_PLACE_ON_SURFACE ));
			//	}
			//}
		}
	}

	override bool IsBasebuildingKit()
	{
		return true;
	}
	
    override bool CanPutIntoHands(EntityAI parent)
    {
        return true;
    }

	override void OnItemLocationChanged( EntityAI old_owner, EntityAI new_owner ) 
	{
		super.OnItemLocationChanged( old_owner, new_owner );
	}	
	
	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
	}
	
    override void SetActions()
    {
        super.SetActions();
        AddAction(ActionTogglePlaceObject);
		AddAction(ActionPlaceObject);
    }
	
	//================================================================
	// ADVANCED PLACEMENT
	//================================================================			
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{
		super.OnPlacementComplete( player, position, orientation );
		SetIsDeploySound( true );
	}
	
	override bool IsDeployable()
	{
		return true;
	}
}

class BBPChickenSackWhite extends BBPChickenSackBase
{
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{
		super.OnPlacementComplete( player, position, orientation );
		if ( GetGame().IsServer() )
		{
			BBPChickenCoopKitChicken = GetGame().CreateObject("BBP_Animal_Chicken_White_Tamed", position, false, true );
			BBPChickenCoopKitChicken.SetPosition( position );
			BBPChickenCoopKitChicken.SetOrientation( orientation );
		}
		SetIsDeploySound( true );
	}
}

class BBPChickenSackBrown extends BBPChickenSackBase
{
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{
		super.OnPlacementComplete( player, position, orientation );
		if ( GetGame().IsServer() )
		{
			BBPChickenCoopKitChicken = GetGame().CreateObject("BBP_Animal_Chicken_Brown_Tamed", position, false, true );
			BBPChickenCoopKitChicken.SetPosition( position );
			BBPChickenCoopKitChicken.SetOrientation( orientation );
		}
		SetIsDeploySound( true );
	}
}

class BBPChickenSackSpotted extends BBPChickenSackBase
{
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{
		super.OnPlacementComplete( player, position, orientation );
		if ( GetGame().IsServer() )
		{
			BBPChickenCoopKitChicken = GetGame().CreateObject("BBP_Animal_Chicken_Spotted_Tamed", position, false, true );
			BBPChickenCoopKitChicken.SetPosition( position );
			BBPChickenCoopKitChicken.SetOrientation( orientation );
		}
		SetIsDeploySound( true );
	}
}

class BBPChickenSackAlpha extends BBPChickenSackBase
{
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{
		super.OnPlacementComplete( player, position, orientation );
		if ( GetGame().IsServer() )
		{
			BBPChickenCoopKitChicken = GetGame().CreateObject("BBP_Animal_Chicken_Alpha_Tamed", position, false, true );
			BBPChickenCoopKitChicken.SetPosition( position );
			BBPChickenCoopKitChicken.SetOrientation( orientation );
		}
		SetIsDeploySound( true );
	}
}

class BBP_Chicken_Hologram extends ItemBase {}
