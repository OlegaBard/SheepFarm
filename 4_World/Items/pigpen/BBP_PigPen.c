class BBP_PigPenBase extends Container_Base
{
	#ifdef DAYZ_1_09
	override void OnPlacementComplete( Man player ) 
	{		
		super.OnPlacementComplete( player );
		SetAffectPathgraph( true, false );
		SetSynchDirty();
	}
	#else
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{		
		super.OnPlacementComplete( player, position, orientation );
		SetAffectPathgraph( true, false );
		SetSynchDirty();
	}
	#endif
	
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
		GetGame().ObjectDelete( this );
	}
}

class BBP_PigPen extends BBP_PigPenBase
{
	protected BBP_Animal_Pig_Homed			m_SpawnPig;
	protected Object						m_Burlap;
	protected Object 						m_ClutterCutter;

	void BBP_PigPen()
	{
	}
	
	void ~BBP_PigPen()
	{
		if ( GetGame() )
		{
			DestroyClutterCutter();
		}
	}

	void CreateClutterCutter()
	{
		if ( GetGame().IsMultiplayer() || GetGame().IsServer() )
		{
			if ( !m_ClutterCutter )
			{
				m_ClutterCutter = GetGame().CreateObjectEx( "ClutterCutter6x6", GetPosition(), ECE_PLACE_ON_SURFACE );
				m_ClutterCutter.SetOrientation( GetOrientation() );
			}
		}
	}
	
	void DestroyClutterCutter()
	{
		if ( GetGame().IsMultiplayer() || GetGame().IsServer() )
		{
			if ( m_ClutterCutter )
			{
				GetGame().ObjectDelete( m_ClutterCutter );
			}
		}
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		
		if (m_ClutterCutter && GetGame())
		{
			GetGame().ObjectDelete(m_ClutterCutter);
			m_ClutterCutter = NULL;
		}
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();		
		
		if ( !m_ClutterCutter )
		{		
			CreateClutterCutter();
		}
	}

	override void EEItemAttached(EntityAI item, string slot_name)
	{
		super.EEItemAttached(item, slot_name);
		
		if (slot_name == "Pig1")
		{
			spawn_pig();
		}
	}

	void DeleteAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Pig1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot )
		{
			animalslot.UnlockFromParent();
			animalslot.Delete();
		}
	}

	void spawn_pig()
	{
		vector position = this.GetPosition();
		m_SpawnPig = BBP_Animal_Pig_Homed.Cast(GetGame().CreateObject("BBP_Animal_Pig_Homed", position, false, true));
		set_pen_position();
	}

	void set_pen_position()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnPig && m_SpawnPig.m_SpawnHome )
		{
			m_SpawnPig.m_SpawnHome.SetPosition(position);
			m_SpawnPig.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}
}

class BBP_PigPen_Home extends BBP_PigPenBase
{
	protected BBP_Animal_Pig_Homed			m_SpawnPig;
	protected BBP_Animal_Pig_Homed			m_ParentPig;	
	protected Object						m_Burlap;
	protected Object 						m_ClutterCutter;

	void BBP_PigPen_Home()
	{
	}
	
	void ~BBP_PigPen_Home()
	{
		if ( GetGame() )
		{
			DestroyClutterCutter();
		}
	}

	void CreateClutterCutter()
	{
		if ( GetGame().IsMultiplayer() || GetGame().IsServer() )
		{
			if ( !m_ClutterCutter )
			{
				m_ClutterCutter = GetGame().CreateObjectEx( "ClutterCutter6x6", GetPosition(), ECE_PLACE_ON_SURFACE );
				m_ClutterCutter.SetOrientation( GetOrientation() );
			}
		}
	}
	
	void DestroyClutterCutter()
	{
		if ( GetGame().IsMultiplayer() || GetGame().IsServer() )
		{
			if ( m_ClutterCutter )
			{
				GetGame().ObjectDelete( m_ClutterCutter );
			}
		}
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		
		if (m_ClutterCutter && GetGame())
		{
			GetGame().ObjectDelete(m_ClutterCutter);
			m_ClutterCutter = NULL;
		}
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();		
		
		if ( !m_ClutterCutter )
		{		
			CreateClutterCutter();
		}
		if ( IsAnimalAttached() )
		{		
			spawn_pig();
		}
	}

	void SetParentObject( BBP_Animal_Pig_Homed obj )
	{
		if ( g_Game.IsServer() )
		{
			m_ParentPig = obj;
		}
	}
	
	void RecallAnimal()
	{
		if ( IsAnimalAttached() )
		{
			m_ParentPig.Delete();
			spawn_pig();
		}
	}

	bool IsAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Pig1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot )
		{
			return true;
		}
		return false;
	}

	override void EEItemAttached(EntityAI item, string slot_name)
	{
		super.EEItemAttached(item, slot_name);
		
		BBP_PigSack pigsack = BBP_PigSack.Cast(item);
		ItemBase item_IB = ItemBase.Cast( item );
		if (slot_name == "Pig1")
		{
			if ( item_IB.IsKindOf("BBP_PigSack") )
			{
				spawn_pig();
			}
		}
	}

	override void EEItemDetached(EntityAI item, string slot_name)
	{
		super.EEItemDetached(item, slot_name);
		
		BBP_PigSlot pigslot = BBP_PigSlot.Cast(item);
		ItemBase item_IB = ItemBase.Cast( item );
		if (slot_name == "Pig1")
		{
			if ( item_IB.IsKindOf("BBP_PigSlot") )
			{
				pigslot.UnlockFromParent();
			}
		}
	}

	void DeleteAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Pig1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot )
		{
			animalslot.UnlockFromParent();
			animalslot.Delete();
		}
	}
	
	void spawn_pig()
	{
		vector position = this.GetPosition();
		m_SpawnPig = BBP_Animal_Pig_Homed.Cast(GetGame().CreateObject("BBP_Animal_Pig_Homed", position, false, true));
		set_pen_position();
	}

	void set_pen_position()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnPig && m_SpawnPig.m_SpawnHome )
		{
			m_SpawnPig.m_SpawnHome.SetPosition(position);
			m_SpawnPig.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}
}
