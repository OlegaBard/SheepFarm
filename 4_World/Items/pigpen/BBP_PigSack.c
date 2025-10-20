class BBP_PigSack extends ItemBase
{
	protected Object								BBPBurlapSack;
	protected Object								BBPPig;
	protected bool									m_CanSpawnSack = true;
	
	void BBP_PigSack()
	{
	}

	void ~BBP_PigSack()
	{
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
			ItemBase BBPBurlapSack = ItemBase.Cast(GetGame().CreateObjectEx("BurlapSack", this.GetPosition(), ECE_PLACE_ON_SURFACE ));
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
		if ( GetGame().IsServer() )
		{
			BBPPig = GetGame().CreateObject("BBP_Animal_Pig_Tamed", position, false, true );
			BBPPig.SetPosition( position);
			BBPPig.SetOrientation( orientation );
		}			
		SetIsDeploySound( true );
	}
	
	override bool IsDeployable()
	{
		return true;
	}	
}

class BBP_Pig_Hologram extends ItemBase {}