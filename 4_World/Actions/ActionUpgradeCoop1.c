class ActionUpgradeChickenCoop1CB : ActionContinuousBaseCB
{
	PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(UATimeSpent.DEFAULT_DECONSTRUCT); // use +,-,*,/ to adjust the time.
	}
};

class ActionUpgradeChickenCoop1: ActionContinuousBase
{
	void ActionUpgradeChickenCoop1()
	{
		m_CallbackClass = ActionUpgradeChickenCoop1CB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_ASSEMBLE;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT;
		m_SpecialtyWeight = UASoftSkillsWeight.ROUGH_HIGH;
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTNonRuined( UAMaxDistances.BASEBUILDING );
	}
	
	override string GetText()
	{
		PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
		if ( player )
		{
			return "Build Coop 1";
		}
		
		return "";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{	
        Object targetObject = target.GetObject();
        BBPChickenCoopBase BBPRoof = BBPChickenCoopBase.Cast( targetObject );
        if ( BBPRoof && BBPRoof.Build_Coop(player) )
		{
			string selection = BBPRoof.GetActionComponentName( target.GetComponentIndex() );
			if ( selection == "coop_1" )
			{
				return true;
			}
			return false;
		}
		return false;
	}
	
	override void OnFinishProgressServer( ActionData action_data ) 
	{
		//target existing model
		BBPChickenCoopBase BBPRoof = BBPChickenCoopBase.Cast( action_data.m_Target.GetObject() );
		
		if ( BBPRoof ) 
		{
			//create new model
			vector position = BBPRoof.GetPosition();
			vector orientation = BBPRoof.GetOrientation();
			ItemBase chickencoop = ItemBase.Cast(GetGame().CreateObjectEx("BBP_ChickenCoop1", position, ECE_PLACE_ON_SURFACE ));
			chickencoop.SetPosition( position );
			chickencoop.SetOrientation( orientation );
			
			//delete attachemets
			BBPRoof.DeleteAllAttachments();

			//add damage to tool
			action_data.m_MainItem.DecreaseHealth( UADamageApplied.BUILD, false );
		}
		action_data.m_Player.MessageStatus((BBPRoof.GetPosition()-action_data.m_Player.GetPosition()).ToString());
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
	}
	
	//setup
	override bool SetupAction( PlayerBase player, ActionTarget target, ItemBase item, out ActionData action_data, Param extra_data = NULL )
	{	
		if( super.SetupAction( player, target, item, action_data, extra_data ) )
		{
			SetBuildingAnimation( item );
			
			return true;
		}
		return false;
	}
	
	void SetBuildingAnimation( ItemBase item )
	{
		switch( item.Type() )
		{
			case Shovel:
			case FieldShovel:
				m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DIGMANIPULATE;
				break;
			case Pliers:
				m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_INTERACT;
				break;				
			default:
				m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_ASSEMBLE;
				break;
		}
	}
}
