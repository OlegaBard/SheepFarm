class ActionRemoveChickenCoopBaseCB : ActionContinuousBaseCB
{
	PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime( UATimeSpent.DEFAULT_DECONSTRUCT - 1.5 ); // use +,-,*,/ to adjust the time.  // BBP_BASE_TIME
	}
};

class ActionRemoveChickenCoopBase: ActionContinuousBase
{
	void ActionRemoveChickenCoopBase()
	{
		m_CallbackClass = ActionRemoveChickenCoopBaseCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_DISASSEMBLE;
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
			return "Dismantle Chicken Coop Base";
		}
		
		return "";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		Object targetObject = target.GetObject();
        BBPChickenCoopBase BBPRoof = BBPChickenCoopBase.Cast( targetObject );
        if ( BBPRoof )
		{
			string selection = BBPRoof.GetActionComponentName( target.GetComponentIndex() );
			if ( selection == "base" )
			{
				return true;
			}
			return false;
		}
		return false;
	}
		
	override void OnFinishProgressServer( ActionData action_data ) 
	{
		// target
		BBPChickenCoopBase BBPBottomFrame = BBPChickenCoopBase.Cast( action_data.m_Target.GetObject() );
		
		if (BBPBottomFrame) 
		{
			// logging
			PlayerIdentity myIdentity = PlayerIdentity.Cast(action_data.m_Player.GetIdentity());
			Print(myIdentity.GetName()+" dismantled BBPBottomFrame");
			
			//delete existing model
			BBPBottomFrame.BBP_Destory();
			
			//add damage to tool
			action_data.m_MainItem.DecreaseHealth( UADamageApplied.DISMANTLE, false );
			
			//SPAWNS RETURN MATERIAL, WILL CHANGE!
			vector pos = action_data.m_Player.GetPosition();
			ItemBase Re_Plank = ItemBase.Cast( GetGame().CreateObjectEx("BBPChickenCoopKit", pos, ECE_PLACE_ON_SURFACE) );	// Result Class
		}
		action_data.m_Player.MessageStatus((BBPBottomFrame.GetPosition()-action_data.m_Player.GetPosition()).ToString());
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
	}
}
