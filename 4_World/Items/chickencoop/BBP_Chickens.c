class BBP_Animal_Chicken_F extends Animal_GallusGallusDomesticusF
{
	BBPChickenCoop					m_SpawnHome;
	protected Object				Eggme;
	ref Timer 						BBP_EggSpawns;
	bool 							timer_active;
	
	void hidad()
	{
		if (!BBP_EggSpawns)
			BBP_EggSpawns = 			new Timer( CALL_CATEGORY_SYSTEM );
		
		if ( !BBP_EggSpawns.IsRunning() )
		{
			timer_active = true;
			BBP_EggSpawns.Run(Math.RandomInt(180,600), this, "spawn_egg", NULL, true);
		}
	}
	
	bool timertest()
	{
		if ( timer_active == true)
		{
			return true;
		}
		
		return false;
	}

	bool home_timertest()
	{
		if ( m_SpawnHome && m_SpawnHome.timertest() == true)
		{
			return true;
		}
		
		return false;
	}
	
	void spawn_egg()
	{
		ref TStringArray eggArray  = {"BBPEgg",""};
		Eggme = GetGame().CreateObjectEx(eggArray.GetRandomElement(), this.GetPosition(), ECE_PLACE_ON_SURFACE );
		
		//reset
		BBP_EggSpawns = NULL;
		timer_active = false;
	}
}

//WHITE
class BBP_Animal_GallusGallusDomesticusF_White extends Animal_GallusGallusDomesticusF
{
}

class BBP_Animal_Chicken_White extends BBP_Animal_Chicken_F
{
}

class BBP_Animal_Chicken_White_Tamed extends BBP_Animal_Chicken_White
{
}

class BBP_Animal_Chicken_White_Homed1 extends BBP_Animal_Chicken_White
{
	//BBP_ChickenCoop1_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop1_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop1_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotWhite");
			BBP_ChickenSlotWhite chickenslot = BBP_ChickenSlotWhite.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotWhite));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_White_Homed2 extends BBP_Animal_Chicken_White
{
	//BBP_ChickenCoop2_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop2_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop2_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotWhite");
			BBP_ChickenSlotWhite chickenslot = BBP_ChickenSlotWhite.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotWhite));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_White_Homed3 extends BBP_Animal_Chicken_White
{
	//BBP_ChickenCoop3_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop3_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop3_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotWhite");
			BBP_ChickenSlotWhite chickenslot = BBP_ChickenSlotWhite.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotWhite));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

//BROWN
class BBP_Animal_GallusGallusDomesticusF_Brown extends Animal_GallusGallusDomesticusF
{
}

class BBP_Animal_Chicken_Brown extends BBP_Animal_Chicken_F
{
}

class BBP_Animal_Chicken_Brown_Tamed extends BBP_Animal_Chicken_Brown
{
}

class BBP_Animal_Chicken_Brown_Homed1 extends BBP_Animal_Chicken_Brown
{
	//BBP_ChickenCoop1_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop1_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop1_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotBrown");
			BBP_ChickenSlotBrown chickenslot = BBP_ChickenSlotBrown.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotBrown));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_Brown_Homed2 extends BBP_Animal_Chicken_Brown
{
	//BBP_ChickenCoop2_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop2_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop2_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotBrown");
			BBP_ChickenSlotBrown chickenslot = BBP_ChickenSlotBrown.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotBrown));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_Brown_Homed3 extends BBP_Animal_Chicken_Brown
{
	//BBP_ChickenCoop3_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop3_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop3_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotBrown");
			BBP_ChickenSlotBrown chickenslot = BBP_ChickenSlotBrown.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotBrown));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

//SPOTTED
class BBP_Animal_GallusGallusDomesticusF_Spotted extends Animal_GallusGallusDomesticusF
{
}

class BBP_Animal_Chicken_Spotted extends BBP_Animal_Chicken_F
{
}

class BBP_Animal_Chicken_Spotted_Tamed extends BBP_Animal_Chicken_Spotted
{
}

class BBP_Animal_Chicken_Spotted_Homed1 extends BBP_Animal_Chicken_Spotted
{
	//BBP_ChickenCoop1_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop1_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop1_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotSpotted");
			BBP_ChickenSlotSpotted chickenslot = BBP_ChickenSlotSpotted.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotSpotted));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_Spotted_Homed2 extends BBP_Animal_Chicken_Spotted
{
	//BBP_ChickenCoop2_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop2_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop2_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotSpotted");
			BBP_ChickenSlotSpotted chickenslot = BBP_ChickenSlotSpotted.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotSpotted));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_Spotted_Homed3 extends BBP_Animal_Chicken_Spotted
{
	//BBP_ChickenCoop3_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop3_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop3_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotSpotted");
			BBP_ChickenSlotSpotted chickenslot = BBP_ChickenSlotSpotted.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotSpotted));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

//Alpha Cock
class BBP_Animal_Chicken_Alpha extends Animal_GallusGallusDomesticus
{
	BBPChickenCoop					m_SpawnHome;
	ref Timer 						BBP_FeedTimer;
	bool 							timer_active;
	
	void hidad()
	{
		if (!BBP_FeedTimer)
			BBP_FeedTimer = 			new Timer( CALL_CATEGORY_SYSTEM );
		
		if ( !BBP_FeedTimer.IsRunning() )
		{
			timer_active = true;
			BBP_FeedTimer.Run(Math.RandomInt(180,600), this, "end_timer", NULL, true);
		}
	}
	
	bool timertest()
	{
		if ( timer_active == true)
		{
			return true;
		}
		
		return false;
	}

	bool home_timertest()
	{
		return false;
	}
	
	void end_timer()
	{
		//reset
		BBP_FeedTimer = NULL;
		timer_active = false;
	}
}

class BBP_Animal_Chicken_Alpha_Tamed extends BBP_Animal_Chicken_Alpha
{
}

class BBP_Animal_Chicken_Alpha_Homed1 extends BBP_Animal_Chicken_Alpha
{
	//BBP_ChickenCoop1_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop1_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop1_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotAlpha");
			BBP_ChickenSlotAlpha chickenslot = BBP_ChickenSlotAlpha.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotAlpha));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_Alpha_Homed2 extends BBP_Animal_Chicken_Alpha
{
	//BBP_ChickenCoop2_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop2_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop2_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotAlpha");
			BBP_ChickenSlotAlpha chickenslot = BBP_ChickenSlotAlpha.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotAlpha));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}

class BBP_Animal_Chicken_Alpha_Homed3 extends BBP_Animal_Chicken_Alpha
{
	//BBP_ChickenCoop3_Home			m_SpawnHome;

    override void EEInit()
	{
		super.EEInit();
		Spawn_Home();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		if (m_SpawnHome)
		{
			m_SpawnHome.DeleteAnimalAttached();
		}
	}

	void Spawn_Home()
	{
		vector position = this.GetPosition();
		m_SpawnHome = BBP_ChickenCoop3_Home.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop3_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_ChickenSlotAlpha");
			BBP_ChickenSlotAlpha chickenslot = BBP_ChickenSlotAlpha.Cast(m_SpawnHome.GetAttachmentByType(BBP_ChickenSlotAlpha));
			chickenslot.LockToParent();
		}
	}

    override void EEKilled( Object killer )
	{
		IsSlaughtered();
		super.EEKilled( killer );
	}

    void IsSlaughtered()
	{
		if (m_SpawnHome)
        {
			if (m_SpawnHome.timertest() == true)
			{
				m_SpawnHome.abort_chick();
			}
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}
