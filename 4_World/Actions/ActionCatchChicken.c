class ActionCatchChicken: ActionSingleUseBase
{
	protected Object			BBPChickenCatch;
	int chicken_type = 0;
	
	void ActionCatchChicken()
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
		
		if ( body_EAI && body_EAI.IsAlive() )
		{
			if ( (body_EAI.IsInherited(BBP_Animal_Chicken_Alpha) || body_EAI.IsInherited(Animal_GallusGallusDomesticus) ) && ( !body_EAI.IsInherited(Animal_GallusGallusDomesticusF_White) && !body_EAI.IsInherited(Animal_GallusGallusDomesticusF_Brown) && !body_EAI.IsInherited(Animal_GallusGallusDomesticusF_Spotted) && !body_EAI.IsInherited(BBP_Animal_Chicken_White) && !body_EAI.IsInherited(BBP_Animal_Chicken_Brown) && !body_EAI.IsInherited(BBP_Animal_Chicken_Spotted) ) )
			{
				BBP_Animal_Chicken_Alpha chickenalpha = BBP_Animal_Chicken_Alpha.Cast( body_EAI );
				if ( body_EAI.IsKindOf("BBP_Animal_Chicken_Alpha") )
				{
					bool timer_running_alpha = chickenalpha.timertest();
					if ( timer_running_alpha == false )
					{
						chicken_type = 1;
						return true;
					}
				}
				if ( body_EAI.IsKindOf("Animal_GallusGallusDomesticus") && !body_EAI.IsInherited(BBP_Animal_Chicken_Alpha) )
				{
					chicken_type = 1;
					return true;
				}
			}
			if ( body_EAI.IsInherited(Animal_GallusGallusDomesticusF_White) || body_EAI.IsInherited(BBP_Animal_Chicken_White) )
			{
				BBP_Animal_Chicken_F chickenwhite = BBP_Animal_Chicken_F.Cast( body_EAI );
				if ( chickenwhite )
				{
					bool timer_running_white = chickenwhite.timertest();
					bool timer_home_white = chickenwhite.home_timertest();
					if ( timer_running_white == false && timer_home_white == false )
					{
						chicken_type = 2;
						return true;
					}
				}
				if ( body_EAI.IsInherited(Animal_GallusGallusDomesticusF_White) )
				{
					chicken_type = 2;
					return true;
				}
			}
			if ( body_EAI.IsInherited(Animal_GallusGallusDomesticusF_Brown) || body_EAI.IsInherited(BBP_Animal_Chicken_Brown) )
			{
				BBP_Animal_Chicken_F chickenbrown = BBP_Animal_Chicken_F.Cast( body_EAI );
				if ( chickenbrown )
				{
					bool timer_running_brown = chickenbrown.timertest();
					bool timer_home_brown = chickenbrown.home_timertest();
					if ( timer_running_brown == false && timer_home_brown == false )
					{
						chicken_type = 3;
						return true;
					}
				}
				if ( body_EAI.IsInherited(Animal_GallusGallusDomesticusF_Brown) )
				{
					chicken_type = 3;
					return true;
				}
			}
			if ( body_EAI.IsInherited(Animal_GallusGallusDomesticusF_Spotted) || body_EAI.IsInherited(BBP_Animal_Chicken_Spotted) )
			{
				BBP_Animal_Chicken_F chickenspotted = BBP_Animal_Chicken_F.Cast( body_EAI );
				if ( chickenspotted )
				{
					bool timer_running_spotted = chickenspotted.timertest();
					bool timer_home_spotted = chickenspotted.home_timertest();
					if ( timer_running_spotted == false && timer_home_spotted == false )
					{
						chicken_type = 4;
						return true;
					}
				}
				if ( body_EAI.IsInherited(Animal_GallusGallusDomesticusF_Spotted) )
				{
					chicken_type = 4;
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
		Object targetObject = action_data.m_Target.GetObject();
		g_Game.ObjectDelete(targetObject);
		vector targetObjectPos = targetObject.GetPosition();
		
		if(chicken_type == 1)
		{
			BBPChickenCatch = GetGame().CreateObjectEx("BBPChickenSackAlpha", targetObjectPos, ECE_PLACE_ON_SURFACE );
			chicken_type = 0;
		}
		if(chicken_type == 2)
		{
			BBPChickenCatch = GetGame().CreateObjectEx("BBPChickenSackWhite", targetObjectPos, ECE_PLACE_ON_SURFACE );
			chicken_type = 0;
		}
		if(chicken_type == 3)
		{
			BBPChickenCatch = GetGame().CreateObjectEx("BBPChickenSackBrown", targetObjectPos, ECE_PLACE_ON_SURFACE );
			chicken_type = 0;
		}
		if(chicken_type == 4)
		{
			BBPChickenCatch = GetGame().CreateObjectEx("BBPChickenSackSpotted", targetObjectPos, ECE_PLACE_ON_SURFACE );
			chicken_type = 0;
		}
		
		BurlapSack BBPBurlap = BurlapSack.Cast( action_data.m_Player.GetHumanInventory().GetEntityInHands() );
		BBPBurlap.BBP_Destory();

		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight ); 
	}
};
