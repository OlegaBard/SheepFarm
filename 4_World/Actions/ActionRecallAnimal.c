class ActionRecallAnimalCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime( 1 );
	}
};

class ActionRecallAnimal: ActionContinuousBase
{
	void ActionRecallAnimal()
	{
		m_CallbackClass = ActionRecallAnimalCB;
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONMOD_TAKETEMPSELF;
		m_CommandUIDProne = DayZPlayerConstants.CMD_ACTIONFB_TAKETEMPSELF;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_LOW;
	}
	
	override void CreateConditionComponents()  
	{
		m_ConditionItem = new CCINotPresent;
		m_ConditionTarget = new CCTSelf;
	}
	
	override string GetText()
	{
		PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
		if ( player )
		{
			return "Recall Animal";
		}
		
		return "";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{	
		Object targetObject = target.GetObject();
		BBPChickenCoop coopbase = BBPChickenCoop.Cast( targetObject );
		BBP_ChickenCoop1_Home coop1 = BBP_ChickenCoop1_Home.Cast( targetObject );
		BBP_ChickenCoop2_Home coop2 = BBP_ChickenCoop2_Home.Cast( targetObject );
		BBP_ChickenCoop3_Home coop3 = BBP_ChickenCoop3_Home.Cast( targetObject );
		BBP_PigPen_Home pigpen = BBP_PigPen_Home.Cast( targetObject );
		if ( targetObject ) 
		{
			if ( (coop1 && coop1.IsAnimalAttached()) || (coop2 && coop2.IsAnimalAttached()) || (coop3 && coop3.IsAnimalAttached()) || (pigpen && pigpen.IsAnimalAttached()) )
			{
				if (coopbase)
				{
					return true;
				}
				if (pigpen)
				{
					return true;
				}
			}
		}
		return false;
	}

	override bool HasProgress()
	{
		return false;
	}

	override bool HasProneException()
	{
		return true;
	}
	
	override void OnFinishProgressServer( ActionData action_data ) 
	{
		//target model
		BBP_ChickenCoop1_Home coop1 = BBP_ChickenCoop1_Home.Cast( action_data.m_Target.GetObject() );
		BBP_ChickenCoop2_Home coop2 = BBP_ChickenCoop2_Home.Cast( action_data.m_Target.GetObject() );
		BBP_ChickenCoop3_Home coop3 = BBP_ChickenCoop3_Home.Cast( action_data.m_Target.GetObject() );
		BBP_PigPen_Home pigpen = BBP_PigPen_Home.Cast( action_data.m_Target.GetObject() );
		
		//recall
		if ( coop1 )
		{
			coop1.RecallAnimal();
		}
		if ( coop2 )
		{
			coop2.RecallAnimal();
		}
		if ( coop3 )
		{
			coop3.RecallAnimal();
		}
		if ( pigpen )
		{
			pigpen.RecallAnimal();
		}
	}
}
