class ActionPlaceEgg: ActionSingleUseBase
{
	void ActionPlaceEgg()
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
		return "Place Egg [Click]";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		Object targetObject = target.GetObject();
		BBPChickenCoop BBPHatcher = BBPChickenCoop.Cast( targetObject );
		if ( BBPHatcher )
		{
			//bool tester = BBPHatcher.timertest();
			if ( BBPHatcher.HasHenAttached() && !BBPHatcher.timertest() && !player.HasSpawnedHen() )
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
		Object targetObject = action_data.m_Target.GetObject();
		if ( targetObject )
		{
			BBPChickenCoop chickencoop = BBPChickenCoop.Cast( targetObject );
			BBPEgg BBPEggInHand = BBPEgg.Cast( action_data.m_Player.GetHumanInventory().GetEntityInHands() );
			chickencoop.hidad();
			BBPEggInHand.BBP_Destory();
			action_data.m_Player.SetSpawnedHen();
		}
	}
};
