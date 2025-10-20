class ActionUpgradeChickenCoopCB : ActionContinuousBaseCB
{
	PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime(UATimeSpent.DEFAULT_DECONSTRUCT); // use +,-,*,/ to adjust the time.
	}
};

class ActionUpgradeChickenCoop: ActionContinuousBase
{
	protected Object								BBP_Chicken_Coop1;
	void ActionUpgradeChickenCoop()
	{
		m_CallbackClass = ActionUpgradeChickenCoopCB;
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
			return "Build Chicken Coop";
		}
		
		return "";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{	
		Object targetObject = target.GetObject();
		BBPChickenCoopBase BBPChickenCoopUpgrade = BBPChickenCoopBase.Cast( targetObject );
		if ( targetObject )
		{
			if ( BBPChickenCoopUpgrade && BBPChickenCoopUpgrade.Build_Coop(player) )
			{
				return true;
			}
			return false;
		}
		return false;
	}
		
	override void OnFinishProgressServer( ActionData action_data ) 
	{
		//target model
		BBPChickenCoopBase BBPChickenCoopUpgrade = BBPChickenCoopBase.Cast( action_data.m_Target.GetObject() );
		
		if ( BBPChickenCoopUpgrade )
		{
			//create new model
			vector position = BBPChickenCoopUpgrade.GetPosition();
			vector orientation = BBPChickenCoopUpgrade.GetOrientation();
			
			ItemBase BBPChickenCoopKit1 = ItemBase.Cast(GetGame().CreateObjectEx("BBPChickenCoop", position, ECE_PLACE_ON_SURFACE ));
			BBPChickenCoopKit1.SetPosition( position );
			BBPChickenCoopKit1.SetOrientation( orientation );
			//SetSynchDirty();
			
			//delete existing model
			BBPChickenCoopUpgrade.BBP_Destory();
			
			//add damage to tool
			action_data.m_MainItem.DecreaseHealth( UADamageApplied.BUILD, false );
		}
		action_data.m_Player.MessageStatus((BBPChickenCoopUpgrade.GetPosition()-action_data.m_Player.GetPosition()).ToString());
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
	}
}