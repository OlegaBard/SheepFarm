class ActionRemoveChickenFenceCB : ActionContinuousBaseCB
{
	PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime( UATimeSpent.DEFAULT_DECONSTRUCT - 2 ); // use +,-,*,/ to adjust the time.  // BBP_BASE_TIME
	}
};

class ActionRemoveChickenFence: ActionContinuousBase
{

	void ActionRemoveChickenFence()
	{
		m_CallbackClass = ActionRemoveChickenFenceCB;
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
			return "Dismantle Fence";
		}
		
		return "";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{	
		Object targetObject = target.GetObject();
		BBP_Chicken_Fence BBPChickenFence = BBP_Chicken_Fence.Cast( targetObject );
		if ( targetObject ) 
		{				
			if ( BBPChickenFence )
			{	
				return true;
			}
		}
		return false;
	}
		
	override void OnFinishProgressServer( ActionData action_data ) 
	{
		// target
		BBP_Chicken_Fence BBPChickenFence = BBP_Chicken_Fence.Cast( action_data.m_Target.GetObject() );
		
		if (BBPChickenFence) 
		{	
			// logging
			PlayerIdentity myIdentity = PlayerIdentity.Cast(action_data.m_Player.GetIdentity());
			Print(myIdentity.GetName()+" dismantled BBPChickenFence");
			
			//delete existing model
			BBPChickenFence.BBP_Destory();
			
			//add damage to tool
			action_data.m_MainItem.DecreaseHealth( UADamageApplied.DISMANTLE, false );
			
			//SPAWNS RETURN MATERIAL, WILL CHANGE!
			vector pos = action_data.m_Player.GetPosition();
			ItemBase Re_Plank = ItemBase.Cast( GetGame().CreateObjectEx("BBP_Chicken_FenceKit", pos, ECE_PLACE_ON_SURFACE) );	// Result Class
			
		}
		action_data.m_Player.MessageStatus((BBPChickenFence.GetPosition()-action_data.m_Player.GetPosition()).ToString());
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
	}
}
