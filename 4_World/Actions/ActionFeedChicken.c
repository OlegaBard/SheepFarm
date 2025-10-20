class ActionFeedChicken: ActionSingleUseBase
{	
	void ActionFeedChicken()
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
			if ( body_EAI.IsInherited(BBP_Animal_Chicken_Brown) || body_EAI.IsInherited(BBP_Animal_Chicken_White) || body_EAI.IsInherited(BBP_Animal_Chicken_Spotted) )
			{
				BBP_Animal_Chicken_F timer_test = BBP_Animal_Chicken_F.Cast(body_EAI);
				bool tester = timer_test.timertest();
				if ( tester == false )
				{
					return true;
				}
			}
			if ( body_EAI.IsInherited(BBP_Animal_Chicken_Alpha) )
			{
				BBP_Animal_Chicken_Alpha timer_test_alpha = BBP_Animal_Chicken_Alpha.Cast(body_EAI);
				bool testerAlpha = timer_test_alpha.timertest();
				if ( testerAlpha == false )
				{
					return true;
				}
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
		vector targetObjectPos = targetObject.GetPosition();
		vector position = targetObjectPos;
		if ( targetObject && !targetObject.IsInherited(BBP_Animal_Chicken_Alpha) )
		{
			if ( action_data.m_MainItem.GetQuantity() > 9 )
			{
				EntityAI target_EAI = EntityAI.Cast( targetObject );
				BBP_Animal_Chicken_F spawn_eggs = BBP_Animal_Chicken_F.Cast(target_EAI);
				spawn_eggs.hidad();
				action_data.m_MainItem.AddQuantity(-10,true);
			}
		}
		if ( targetObject && targetObject.IsInherited(BBP_Animal_Chicken_Alpha) )
		{
			if ( action_data.m_MainItem.GetQuantity() > 9 )
			{
				EntityAI target_Alpha = EntityAI.Cast( targetObject );
				BBP_Animal_Chicken_Alpha chicken_alpha = BBP_Animal_Chicken_Alpha.Cast(target_Alpha);
				chicken_alpha.hidad();
				action_data.m_MainItem.AddQuantity(-10,true);
				action_data.m_Player.ResetSpawnedHen();
			}
		}
	}
};
