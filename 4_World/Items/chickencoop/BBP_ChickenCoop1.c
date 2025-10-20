class BBP_ChickenCoop1 extends BBPChickenCoop
{
	protected BBP_Animal_Chicken_Alpha_Homed1					m_SpawnChickenAlpha;
	protected BBP_Animal_Chicken_White_Homed1					m_SpawnChickenWhite;
	protected BBP_Animal_Chicken_Brown_Homed1					m_SpawnChickenBrown;
	protected BBP_Animal_Chicken_Spotted_Homed1					m_SpawnChickenSpotted;

	void BBP_ChickenCoop1()
	{
	}
	
	void ~BBP_ChickenCoop1()
	{
	}

	override void EEItemAttached(EntityAI item, string slot_name)
	{
		super.EEItemAttached(item, slot_name);
		
		BBPChickenSackBase chickensack = BBPChickenSackBase.Cast(item);
		ItemBase item_IB = ItemBase.Cast( item );
		if (slot_name == "Chicken1")
		{
			if ( item_IB.IsKindOf("BBPChickenSackAlpha") )
			{
				spawn_chicken_alpha();
			}
			if ( item_IB.IsKindOf("BBPChickenSackWhite") )
			{
				spawn_chicken_white();
			}
			if ( item_IB.IsKindOf("BBPChickenSackBrown") )
			{
				spawn_chicken_brown();
			}
			if ( item_IB.IsKindOf("BBPChickenSackSpotted") )
			{
				spawn_chicken_spotted();
			}
		}
	}

	void DeleteAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot )
		{
			animalslot.UnlockFromParent();
			animalslot.Delete();
		}
	}

	void spawn_chicken_alpha()
	{
		m_SpawnChickenAlpha = BBP_Animal_Chicken_Alpha_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_Alpha_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_alpha();
	}

	void spawn_chicken_white()
	{
		m_SpawnChickenWhite = BBP_Animal_Chicken_White_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_White_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_white();
	}

	void spawn_chicken_brown()
	{
		m_SpawnChickenBrown = BBP_Animal_Chicken_Brown_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_Brown_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_brown();
	}

	void spawn_chicken_spotted()
	{
		m_SpawnChickenSpotted = BBP_Animal_Chicken_Spotted_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_Spotted_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_spotted();
	}

	void set_coop_position_alpha()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenAlpha && m_SpawnChickenAlpha.m_SpawnHome )
		{
			m_SpawnChickenAlpha.m_SpawnHome.SetPosition(position);
			m_SpawnChickenAlpha.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}

	void set_coop_position_white()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenWhite && m_SpawnChickenWhite.m_SpawnHome )
		{
			m_SpawnChickenWhite.m_SpawnHome.SetPosition(position);
			m_SpawnChickenWhite.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}

	void set_coop_position_brown()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenBrown && m_SpawnChickenBrown.m_SpawnHome )
		{
			m_SpawnChickenBrown.m_SpawnHome.SetPosition(position);
			m_SpawnChickenBrown.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}

	void set_coop_position_spotted()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenSpotted && m_SpawnChickenSpotted.m_SpawnHome )
		{
			m_SpawnChickenSpotted.m_SpawnHome.SetPosition(position);
			m_SpawnChickenSpotted.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}
}

class BBP_ChickenCoop1_Home extends BBPChickenCoop
{
	//protected Animal_GallusGallusDomesticus						m_ParentChicken;
	protected BBP_Animal_Chicken_Alpha_Homed1					m_SpawnChickenAlpha;
	protected BBP_Animal_Chicken_White_Homed1					m_SpawnChickenWhite;
	protected BBP_Animal_Chicken_Brown_Homed1					m_SpawnChickenBrown;
	protected BBP_Animal_Chicken_Spotted_Homed1					m_SpawnChickenSpotted;

	void BBP_ChickenCoop1_Home()
	{
	}
	
	void ~BBP_ChickenCoop1_Home()
	{
	}

	override void AfterStoreLoad()
	{
		super.AfterStoreLoad();		
		
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( IsAnimalAttached() )
		{		
			if ( animalslot.IsKindOf("BBP_ChickenSlotAlpha") )
			{
				spawn_chicken_alpha();
			}
			if ( animalslot.IsKindOf("BBP_ChickenSlotWhite") )
			{
				spawn_chicken_white();
			}
			if ( animalslot.IsKindOf("BBP_ChickenSlotBrown") )
			{
				spawn_chicken_brown();
			}
			if ( animalslot.IsKindOf("BBP_ChickenSlotSpotted") )
			{
				spawn_chicken_spotted();
			}
		}
	}
	
	void SetParentObject( Animal_GallusGallusDomesticus obj )
	{
		if ( g_Game.IsServer() )
		{
			m_ParentChicken = obj;
		}
	}

	void RecallAnimal()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( IsAnimalAttached() )
		{
			m_ParentChicken.SetPosition(this.GetChicken1Position());
		}
	}

	override bool IsAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot )
		{
			return true;
		}
		return false;
	}

	override bool HasHenAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot && !animalslot.IsKindOf("BBP_ChickenSlotAlpha") )
		{
			return true;
		}
		return false;
	}

	override void EEItemAttached(EntityAI item, string slot_name)
	{
		super.EEItemAttached(item, slot_name);
		
		BBPChickenSackBase chickensack = BBPChickenSackBase.Cast(item);
		ItemBase item_IB = ItemBase.Cast( item );
		if (slot_name == "Chicken1")
		{
			if ( item_IB.IsKindOf("BBPChickenSackAlpha") )
			{
				spawn_chicken_alpha();
			}
			if ( item_IB.IsKindOf("BBPChickenSackWhite") )
			{
				spawn_chicken_white();
			}
			if ( item_IB.IsKindOf("BBPChickenSackBrown") )
			{
				spawn_chicken_brown();
			}
			if ( item_IB.IsKindOf("BBPChickenSackSpotted") )
			{
				spawn_chicken_spotted();
			}
		}
	}

	override void EEItemDetached(EntityAI item, string slot_name)
	{
		super.EEItemDetached(item, slot_name);
		
		BBP_ChickenSlotBase chickenslot = BBP_ChickenSlotBase.Cast(item);
		if (slot_name == "Chicken1")
		{
			chickenslot.UnlockFromParent();
		}
	}

	void DeleteAnimalAttached()
	{
		int slot_id;
		slot_id = InventorySlots.GetSlotIdFromString("Chicken1");
		ItemBase animalslot = ItemBase.Cast( GetInventory().FindAttachment(slot_id) );
		if ( animalslot )
		{
			animalslot.UnlockFromParent();
			animalslot.Delete();
		}
	}
	
	void spawn_chicken_alpha()
	{
		m_SpawnChickenAlpha = BBP_Animal_Chicken_Alpha_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_Alpha_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_alpha();
	}

	void spawn_chicken_white()
	{
		m_SpawnChickenWhite = BBP_Animal_Chicken_White_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_White_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_white();
	}

	void spawn_chicken_brown()
	{
		m_SpawnChickenBrown = BBP_Animal_Chicken_Brown_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_Brown_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_brown();
	}

	void spawn_chicken_spotted()
	{
		m_SpawnChickenSpotted = BBP_Animal_Chicken_Spotted_Homed1.Cast(GetGame().CreateObject("BBP_Animal_Chicken_Spotted_Homed1", this.GetChicken1Position(), false, true));
		set_coop_position_spotted();
	}

	void set_coop_position_alpha()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenAlpha && m_SpawnChickenAlpha.m_SpawnHome )
		{
			m_SpawnChickenAlpha.m_SpawnHome.SetPosition(position);
			m_SpawnChickenAlpha.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}

	void set_coop_position_white()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenWhite && m_SpawnChickenWhite.m_SpawnHome )
		{
			m_SpawnChickenWhite.m_SpawnHome.SetPosition(position);
			m_SpawnChickenWhite.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}

	void set_coop_position_brown()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenBrown && m_SpawnChickenBrown.m_SpawnHome )
		{
			m_SpawnChickenBrown.m_SpawnHome.SetPosition(position);
			m_SpawnChickenBrown.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}

	void set_coop_position_spotted()
	{
		vector position = this.GetPosition();
		vector orientation = this.GetOrientation();
		if ( m_SpawnChickenSpotted && m_SpawnChickenSpotted.m_SpawnHome )
		{
			m_SpawnChickenSpotted.m_SpawnHome.SetPosition(position);
			m_SpawnChickenSpotted.m_SpawnHome.SetOrientation(orientation);
		}
		this.Delete();
	}
}
