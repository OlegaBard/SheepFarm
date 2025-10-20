class ActionCatchPig: ActionSingleUseBase
{	
	protected Object			BBPPigCatch;

	void ActionCatchPig()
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
		return "Catch [Click]";
	}
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		EntityAI body_EAI;
		Class.CastTo(body_EAI, target.GetObject());
		if ( body_EAI  &&  body_EAI.IsAlive()  &&  body_EAI.IsInherited(Animal_SusDomesticus) )
		{
			return true;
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
		g_Game.ObjectDelete(targetObject);
		vector targetObjectPos = targetObject.GetPosition();
		BBPPigCatch = GetGame().CreateObjectEx("BBP_PigSack", targetObjectPos, ECE_PLACE_ON_SURFACE );
		BurlapSack BBPBurlap = BurlapSack.Cast( action_data.m_Player.GetHumanInventory().GetEntityInHands() );
		BBPBurlap.BBP_Destory();
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
	}
};
