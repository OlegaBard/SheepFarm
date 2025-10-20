class ActionFeedPig: ActionSingleUseBase
{	
	void ActionFeedPig()
	{
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_MEDIUM;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_DROPITEM_HANDS;
		m_FullBody = false;
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINonRuined;
		m_ConditionTarget = new CCTDummy;
	}

	override bool HasTarget()
	{
		return true;
	}
	
	override string GetText()
	{
		return "Feed [Click]";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		EntityAI body_EAI;
		Class.CastTo(body_EAI, target.GetObject());
		if ( body_EAI && body_EAI.IsAlive() )
		{
			if ( body_EAI.IsInherited(BBP_Animal_Pig) )
			{
				return true;
			}
		}
		return false;
	}
	
	void OnExecuteServer( ActionData action_data )
	{	
		Process(action_data);
	}
	
	void Process( ActionData action_data )
	{
		EntityAI targetObject = EntityAI.Cast(action_data.m_Target.GetObject());
		if ( targetObject && targetObject.IsInherited(BBP_Animal_Pig) )
		{
			action_data.m_MainItem.Delete();
		}
	}
};
