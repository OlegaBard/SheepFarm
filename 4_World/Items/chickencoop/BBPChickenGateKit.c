class BBP_Chicken_GateKit extends ItemBase
{
	ref protected EffectSound 						m_DeployLoopSound;
	protected Object								BPP_CHICKEN_FENCE1;
	
	void BBP_Chicken_FenceKit()
	{
		RegisterNetSyncVariableBool("m_IsSoundSynchRemote");
		//setCanSnap(true);
	}
	
	override void EEInit()
	{
		super.EEInit();
	}

	override bool IsBasebuildingKit()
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
		
		if ( IsDeploySound() )
		{
			PlayDeploySound();
		}
				
		if ( CanPlayDeployLoopSound() )
		{
			PlayDeployLoopSound();
		}
					
		if ( m_DeployLoopSound && !CanPlayDeployLoopSound() )
		{
			StopDeployLoopSound();
		}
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
			BPP_CHICKEN_FENCE1 = GetGame().CreateObjectEx("BBP_Chicken_Gate", position, ECE_PLACE_ON_SURFACE );
			BPP_CHICKEN_FENCE1.SetPosition( position );
			BPP_CHICKEN_FENCE1.SetOrientation( orientation );
		}	
		SetIsDeploySound( true );
	}
	
	override bool IsDeployable()
	{
		return true;
	}	
	
	override string GetDeploySoundset()
	{
		return "putDown_FenceKit_SoundSet";
	}
	
	override string GetLoopDeploySoundset()
	{
		return "BarbedWire_Deploy_loop_SoundSet";
	}
	
	void PlayDeployLoopSound()
	{		
		if ( GetGame().IsMultiplayer() && GetGame().IsClient() || !GetGame().IsMultiplayer() )
		{		
			m_DeployLoopSound = SEffectManager.PlaySound( GetLoopDeploySoundset(), GetPosition() );
		}
	}
	
	void StopDeployLoopSound()
	{
		if ( GetGame().IsMultiplayer() && GetGame().IsClient() || !GetGame().IsMultiplayer() )
		{	
			m_DeployLoopSound.SoundStop();
			delete m_DeployLoopSound;
		}
	}
}
