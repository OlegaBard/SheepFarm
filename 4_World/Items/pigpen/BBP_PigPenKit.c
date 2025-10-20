class BBP_PigPenKit extends Inventory_Base
{
	ref protected EffectSound 						m_DeployLoopSound;
	protected Object								m_PigPen;
	
	void BBP_PigPenKit()
	{
		RegisterNetSyncVariableBool("m_IsSoundSynchRemote");
	}
	
	override void EEInit()
	{
		super.EEInit();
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
			ItemBase m_PigPen = ItemBase.Cast(GetGame().CreateObjectEx("BBP_PigPen", position, ECE_PLACE_ON_SURFACE ));
			m_PigPen.SetPosition( position );
			m_PigPen.SetOrientation( orientation );
			
			Object	m_ClutterCutter;
			if (m_ClutterCutter)
			{
				GetGame().ObjectDelete(m_ClutterCutter);
				m_ClutterCutter = NULL;
			}
			if (!m_ClutterCutter)
			{		
				m_ClutterCutter = GetGame().CreateObjectEx( "ClutterCutter6x6", position, ECE_PLACE_ON_SURFACE );
				m_ClutterCutter.SetPosition( position );
				m_ClutterCutter.SetOrientation( orientation );
			}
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
