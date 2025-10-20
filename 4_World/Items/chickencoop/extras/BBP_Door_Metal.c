class BBP_Door_Metal : Barrel_ColorBase
{   
    protected ref OpenableBehaviour m_OpenableBBP;
    void BBP_Door_Metal()
    {   
        m_OpenableBBP = new OpenableBehaviour(false);
        RegisterNetSyncVariableBool("m_OpenableBBP.m_IsOpened");
    }

    override void Open()
    {
        m_OpenableBBP.Open();
        GetInventory().UnlockInventory(HIDE_INV_FROM_SCRIPT);
        SoundSynchRemote();
        UpdateVisualState();
    }     
    override void Close()
    {
        m_OpenableBBP.Close();
        UpdateVisualState();
        SoundSynchRemote();
    }
    override bool IsOpen()
    {
        return m_OpenableBBP.IsOpened();
    }
    override void UpdateVisualState()
    {
        if ( IsOpen() )
        {
			SetAnimationPhase("Doors1",1);
        }
        else
        {
			SetAnimationPhase("Doors1",0);
        }
    }

    override bool IsLocked()
    {
        return false;
    }
    bool CanOpenBBPDoor()
    {
        if (!IsOpen() && !IsLocked() )
        {
            return true;
        }
        
        return false;
    }

    override void EEItemAttached( EntityAI item, string slot_name )
    {
        super.EEItemAttached( item, slot_name );
        
    }
    override bool CanUseConstruction()
    {
        return true;
    }
	
	
	////////////////////////////////////////////////////
	override void OnVariablesSynchronized()
	{
		super.OnVariablesSynchronized();
				
		if ( IsPlaceSound() )
		{
			PlayPlaceSound();
		}
		else
		{
			if ( IsOpen() && IsSoundSynchRemote() && !IsBeingPlaced() )
			{
				SoundBarrelOpenPlay();
			}
			
			if ( !IsOpen() && IsSoundSynchRemote() && !IsBeingPlaced() )
			{
				SoundBarrelClosePlay();
			}
		}
		
		UpdateVisualState();
	}
	
	void SoundBarrelOpenPlay()
	{
		EffectSound sound =	SEffectManager.PlaySound( "DoorWoodTowerOpen_SoundSet", GetPosition() );
		sound.SetSoundAutodestroy( true );
	}
	
	void SoundBarrelClosePlay()
	{
		EffectSound sound =	SEffectManager.PlaySound( "DoorWoodTowerOpen_SoundSet", GetPosition() );
		sound.SetSoundAutodestroy( true );
	}
	
	int getQuantity( string slotName )
	{
		int slot_id;
        ItemBase ingredient;
		slot_id = InventorySlots.GetSlotIdFromString(slotName);
		ingredient = ItemBase.Cast( GetInventory().FindAttachment(slot_id) ); 
		return ingredient.GetQuantity();
	}
	
	void removeQuanity( int amount, string slotName )
	{
		int slot_id;
        ItemBase ingredient;
		slot_id = InventorySlots.GetSlotIdFromString(slotName);
		ingredient = ItemBase.Cast( GetInventory().FindAttachment(slot_id) ); 
		ingredient.SetQuantity(ingredient.GetQuantity() - amount);
	}
	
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
	
	//Destroy
	void BBP_Destory()
	{
		//delete object
		GetGame().ObjectDelete( this );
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
	
	bool IsFacingFront( PlayerBase player, string selection )
    {
        vector metal_pos = GetPosition();
        vector player_pos = player.GetPosition();
        vector metal_dir = GetDirection();
        
        vector metal_player_dir = player_pos - metal_pos;
        metal_player_dir.Normalize();
        metal_dir.Normalize();
        
        if ( metal_dir.Length() != 0 )
        {
            float dot = vector.Dot( metal_player_dir, metal_dir );
            
            if ( dot > 0 )
            {
                return true;
            }
        }
        
        return false;
    }
    
    bool IsFacingBack( PlayerBase player, string selection )
    {
        return !IsFacingFront( player, selection );
    }
}