class BBPChickenCoopBaseBase extends Container_Base
{
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{		
		super.OnPlacementComplete( player, position, orientation );
		SetAffectPathgraph( true, false );
		SetSynchDirty();
	}
	
	override bool CanPutInCargo( EntityAI parent )
    {
        if( !super.CanPutInCargo(parent) ) {return false;}        
        if ( GetNumberOfItems() == 0 )
        {
            return false;
        }
        return false;
    }
    
    override bool CanPutIntoHands(EntityAI parent)
    {
        if( !super.CanPutIntoHands( parent ) )
        {
            return false;
        }
        if ( GetNumberOfItems() == 0 )
        {
            return false;
        }
        return false;
    }
	
	void BBP_Destory()
	{
		//delete object
		GetGame().ObjectDelete( this );
	}
}

class BBPChickenCoopBase extends BBPChickenCoopBaseBase
{
	bool Build_Coop( PlayerBase player )
	{
		int slot_id1;
		int slot_id2;
		int slot_id3;
		slot_id1 = InventorySlots.GetSlotIdFromString("Material_BBP_WoodenPlanks_5");
		ItemBase bbpplanks5 = ItemBase.Cast( GetInventory().FindAttachment(slot_id1) );
		
		slot_id2 = InventorySlots.GetSlotIdFromString("Material_BBPNails_10");
		ItemBase bbpnails10 = ItemBase.Cast( GetInventory().FindAttachment(slot_id2) );
		
		slot_id3 = InventorySlots.GetSlotIdFromString("Material_BBP_MetalSheets_1");
		ItemBase bbpmetal1 = ItemBase.Cast( GetInventory().FindAttachment(slot_id3) );
		if ( bbpplanks5.GetQuantity() == 5 && bbpnails10.GetQuantity() == 10 && bbpmetal1.GetQuantity() == 1 )
		{
			return true;
		}
		return false;
	}

	void DeleteAllAttachments()
	{
		int slot_id1 = InventorySlots.GetSlotIdFromString("Material_BBP_WoodenPlanks_5");
		int slot_id2 = InventorySlots.GetSlotIdFromString("Material_BBPNails_10");
		int slot_id3 = InventorySlots.GetSlotIdFromString("Material_BBP_MetalSheets_1");
		ItemBase bbpplanks5 = ItemBase.Cast( GetInventory().FindAttachment(slot_id1) );
		ItemBase bbpnails10 = ItemBase.Cast( GetInventory().FindAttachment(slot_id2) );
		ItemBase bbpmetal1 = ItemBase.Cast( GetInventory().FindAttachment(slot_id3) );
		bbpplanks5.Delete();
		bbpnails10.Delete();
		bbpmetal1.Delete();
	}
}

class BBPChickenCoop extends BBPChickenCoopBaseBase
{
	protected Animal_GallusGallusDomesticus						m_ParentChicken;
	protected Object											Hatchme;
	ref Timer 													BBP_HatchEgg;
	bool 														timer_active;

	void hidad()
	{
		if (!BBP_HatchEgg)
			BBP_HatchEgg = 			new Timer( CALL_CATEGORY_SYSTEM );
		
		if ( !BBP_HatchEgg.IsRunning() )
		{
			timer_active = true;
			BBP_HatchEgg.Run(540, this, "spawn_chick", NULL, true);
		}
		ShowEgg();
	}
	
	bool timertest()
	{
		if ( timer_active == true)
		{
			return true;
		}
		
		return false;
	}
	
	void spawn_chick()
	{
		ref TStringArray chickenArray = {"BBP_Animal_Chicken_White_Tamed","BBP_Animal_Chicken_Brown_Tamed","BBP_Animal_Chicken_Spotted_Tamed","BBP_Animal_Chicken_Alpha_Tamed"};
		Hatchme = GetGame().CreateObject(chickenArray.GetRandomElement(), this.GetPosition(), false, true);
		
		//reset
		BBP_HatchEgg = NULL;
		timer_active = false;
		HideEgg();
	}

	void abort_chick()
	{
		//reset
		BBP_HatchEgg = NULL;
		timer_active = false;
		HideEgg();
	}

	void ShowEgg()
	{
		//show egg
		SetAnimationPhase( "Doors1", 0 );
	}

	void HideEgg()
	{
		//hide egg
		SetAnimationPhase( "Doors1", 1 );
	}

	override bool CanReceiveAttachment( EntityAI attachment, int slotId )
	{
		if ( timertest() )
			return false;
		
		return super.CanReceiveAttachment(attachment, slotId);
	}

	bool IsAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot1 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		slot_id = InventorySlots.GetSlotIdFromString("Chicken2");
		ItemBase animalslot2 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		slot_id = InventorySlots.GetSlotIdFromString("Chicken3");
		ItemBase animalslot3 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot1 )
		{
			return true;
		}
		if ( animalslot2 )
		{
			return true;
		}
		if ( animalslot3 )
		{
			return true;
		}
		return false;
	}

	bool HasHenAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot1 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		slot_id = InventorySlots.GetSlotIdFromString("Chicken2");
		ItemBase animalslot2 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		slot_id = InventorySlots.GetSlotIdFromString("Chicken3");
		ItemBase animalslot3 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot1 && !animalslot1.IsKindOf("BBP_ChickenSlotAlpha") )
		{
			return true;
		}
		if ( animalslot2 && !animalslot2.IsKindOf("BBP_ChickenSlotAlpha") )
		{
			return true;
		}
		if ( animalslot3 && !animalslot3.IsKindOf("BBP_ChickenSlotAlpha") )
		{
			return true;
		}
		return false;
	}

	void DeleteAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot1 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		slot_id = InventorySlots.GetSlotIdFromString("Chicken2");
		ItemBase animalslot2 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		slot_id = InventorySlots.GetSlotIdFromString("Chicken3");
		ItemBase animalslot3 = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot1 )
		{
			animalslot1.UnlockFromParent();
			animalslot1.Delete();
		}
		if ( animalslot2 )
		{
			animalslot2.UnlockFromParent();
			animalslot2.Delete();
		}
		if ( animalslot3 )
		{
			animalslot3.UnlockFromParent();
			animalslot3.Delete();
		}
	}

	void SetParentObject( Animal_GallusGallusDomesticus obj )
	{
		if ( g_Game.IsServer() )
		{
			m_ParentChicken = obj;
		}
	}

	vector GetChicken1Position()
	{
		if ( MemoryPointExists( "Chicken01" ) )
		{
			vector position;
			position = GetMemoryPointPos( "Chicken01" );
			
			return ModelToWorld( position );
		}
		return GetPosition();
	}

	vector GetChicken2Position()
	{
		if ( MemoryPointExists( "Chicken02" ) )
		{
			vector position;
			position = GetMemoryPointPos( "Chicken02" );
			
			return ModelToWorld( position );
		}
		return GetPosition();
	}

	vector GetChicken3Position()
	{
		if ( MemoryPointExists( "Chicken03" ) )
		{
			vector position;
			position = GetMemoryPointPos( "Chicken03" );
			
			return ModelToWorld( position );
		}
		return GetPosition();
	}
}
