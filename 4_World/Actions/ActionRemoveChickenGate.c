class ActionRemoveChickenGateCB : ActionContinuousBaseCB
{
	PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime( UATimeSpent.DEFAULT_DECONSTRUCT - 2 ); // use +,-,*,/ to adjust the time.  // BBP_BASE_TIME
	}
};

class ActionRemoveChickenGate: ActionContinuousBase
{

	void ActionRemoveChickenGate()
	{
		m_CallbackClass = ActionRemoveChickenGateCB;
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
			return "Dismantle Gate";
		}
		
		return "";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{	
		Object targetObject = target.GetObject();
		BBP_Chicken_Gate BBPBottomFrame = BBP_Chicken_Gate.Cast( targetObject );
		if ( targetObject ) 
		{				
			if ( BBPBottomFrame )
			{	
				return true;
			}
		}
		return false;
	}
		
	override void OnFinishProgressServer( ActionData action_data ) 
	{
		// target
		BBP_Chicken_Gate BBPBottomFrame = BBP_Chicken_Gate.Cast( action_data.m_Target.GetObject() );
		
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
			ItemBase Re_Plank = ItemBase.Cast( GetGame().CreateObjectEx("BBP_Chicken_GateKit", pos, ECE_PLACE_ON_SURFACE) );	// Result Class
			
		}
		action_data.m_Player.MessageStatus((BBPBottomFrame.GetPosition()-action_data.m_Player.GetPosition()).ToString());
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
	}
}
