class BBP_Animal_Pig extends Animal_SusDomesticus
{
}

class BBP_Animal_Pig_Tamed extends BBP_Animal_Pig
{
}

class BBP_Animal_Pig_Homed extends BBP_Animal_Pig
{
    BBP_PigPen_Home			m_SpawnHome;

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
		m_SpawnHome = BBP_PigPen_Home.Cast(GetGame().CreateObjectEx("BBP_PigPen_Home", position, ECE_PLACE_ON_SURFACE));
		if (m_SpawnHome)
		{
			m_SpawnHome.SetParentObject( this );
			m_SpawnHome.GetInventory().CreateAttachment("BBP_PigSlot");
			BBP_PigSlot pigslot = BBP_PigSlot.Cast(m_SpawnHome.GetAttachmentByType(BBP_PigSlot));
			pigslot.LockToParent();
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
			m_SpawnHome.DeleteAnimalAttached();
        }
	}
}
