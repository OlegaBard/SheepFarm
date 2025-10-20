modded class Hammer
{
	override void SetActions() 
	{
		super.SetActions();
		//Construct
		AddAction(ActionUpgradeChickenCoop1);
		AddAction(ActionUpgradeChickenCoop2);
		AddAction(ActionUpgradeChickenCoop3);
	}
}

modded class Hatchet
{
	override void SetActions() 
	{
		super.SetActions();
		
		//Construct
		AddAction(ActionUpgradeChickenCoop1);
		AddAction(ActionUpgradeChickenCoop2);
		AddAction(ActionUpgradeChickenCoop3);
		//Destroy
		AddAction(ActionRemoveChickenFence);
		AddAction(ActionRemoveChickenGate);
		AddAction(ActionRemoveChickenCoop1);
		AddAction(ActionRemoveChickenCoop2);
		AddAction(ActionRemoveChickenCoop3);
		AddAction(ActionRemoveChickenCoopBase);
		AddAction(ActionRemovePigPen);
	}	
}

modded class SledgeHammer
{
	override void SetActions() 
	{
		super.SetActions();
		//Destroy
		AddAction(ActionRemoveChickenFence);
		AddAction(ActionRemoveChickenGate);
		AddAction(ActionRemoveChickenCoop1);
		AddAction(ActionRemoveChickenCoop2);
		AddAction(ActionRemoveChickenCoop3);
		AddAction(ActionRemoveChickenCoopBase);
		AddAction(ActionRemovePigPen);
	}	
}

modded class WoodAxe
{
	override void SetActions() 
	{
		super.SetActions();
		//Destroy
		AddAction(ActionRemoveChickenFence);
		AddAction(ActionRemoveChickenGate);
		AddAction(ActionRemoveChickenCoop1);
		AddAction(ActionRemoveChickenCoop2);
		AddAction(ActionRemoveChickenCoop3);
		AddAction(ActionRemoveChickenCoopBase);
		AddAction(ActionRemovePigPen);
	}	
}

modded class FirefighterAxe
{
	override void SetActions() 
	{
		super.SetActions();
		//Destroy
		AddAction(ActionRemoveChickenFence);
		AddAction(ActionRemoveChickenGate);
		AddAction(ActionRemoveChickenCoop1);
		AddAction(ActionRemoveChickenCoop2);
		AddAction(ActionRemoveChickenCoop3);
		AddAction(ActionRemoveChickenCoopBase);
		AddAction(ActionRemovePigPen);
	}	
}
