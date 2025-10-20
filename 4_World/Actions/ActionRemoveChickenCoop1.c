class ActionRemoveChickenCoop1CB : ActionContinuousBaseCB
{
	PlayerBase player = PlayerBase.Cast( GetGame().GetPlayer() );
	override void CreateActionComponent()
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime( UATimeSpent.DEFAULT_DECONSTRUCT - 1.5 ); // use +,-,*,/ to adjust the time.  // BBP_BASE_TIME
	}
};

class ActionRemoveChickenCoop1: ActionContinuousBase
{
	void ActionRemoveChickenCoop1()
	{
		m_CallbackClass = ActionRemoveChickenCoop1CB;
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
			return "Dismantle Chicken Coop 1";
		}
		
		return "";
	}

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{	
		Object targetObject = target.GetObject();
		BBP_ChickenCoop1 BBPBottomFrame = BBP_ChickenCoop1.Cast( targetObject );
		BBP_ChickenCoop1_Home BBPBottomFrame2 = BBP_ChickenCoop1_Home.Cast( targetObject );
		if ( targetObject ) 
		{
			if ( BBPBottomFrame || BBPBottomFrame2 )
			{	
				return true;
			}
		}
		return false;
	}
		
	override void OnFinishProgressServer( ActionData action_data ) 
	{
		//target model
		BBP_ChickenCoop1 BBPBottomFrame = BBP_ChickenCoop1.Cast( action_data.m_Target.GetObject() );
		BBP_ChickenCoop1_Home BBPBottomFrame2 = BBP_ChickenCoop1_Home.Cast( action_data.m_Target.GetObject() );
		
		if ( BBPBottomFrame || BBPBottomFrame2 ) 
		{
			//logging
			PlayerIdentity myIdentity = PlayerIdentity.Cast(action_data.m_Player.GetIdentity());
			Print(myIdentity.GetName()+" dismantled BBP_ChickenCoop1");
			
			//delete existing model
			if ( BBPBottomFrame )
			{
				BBPBottomFrame.Delete();
			}
			if ( BBPBottomFrame2 )
			{
				BBPBottomFrame2.Delete();
			}
			
			//add damage to tool
			action_data.m_MainItem.DecreaseHealth( UADamageApplied.DISMANTLE, false );
			
			vector pos = action_data.m_Player.GetPosition();
			ItemBase Re_Plank = ItemBase.Cast( GetGame().CreateObjectEx("WoodenPlank", pos, ECE_PLACE_ON_SURFACE) );
			Re_Plank.SetQuantity( Math.Round( action_data.m_Player.GetSoftSkillsManager().AddSpecialtyBonus( 5, this.GetSpecialtyWeight() ) ), true );
			ItemBase Re_Metal = ItemBase.Cast( GetGame().CreateObjectEx("MetalPlate", pos, ECE_PLACE_ON_SURFACE) );	
			Re_Metal.SetQuantity( Math.Round( action_data.m_Player.GetSoftSkillsManager().AddSpecialtyBonus( 1, this.GetSpecialtyWeight() ) ), true );
			ItemBase Re_Nails = ItemBase.Cast( GetGame().CreateObjectEx("Nail", pos, ECE_PLACE_ON_SURFACE) );	
			Re_Nails.SetQuantity( Math.Round( action_data.m_Player.GetSoftSkillsManager().AddSpecialtyBonus( 10, this.GetSpecialtyWeight() ) ), true );
		}
		if ( BBPBottomFrame )
		{
			action_data.m_Player.MessageStatus((BBPBottomFrame.GetPosition()-action_data.m_Player.GetPosition()).ToString());
		}
		if ( BBPBottomFrame2 )
		{
			action_data.m_Player.MessageStatus((BBPBottomFrame2.GetPosition()-action_data.m_Player.GetPosition()).ToString());
		}
		action_data.m_Player.GetSoftSkillsManager().AddSpecialty( m_SpecialtyWeight );
	}
}
