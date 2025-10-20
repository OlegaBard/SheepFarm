class BBPEgg extends Edible_Base
{
	override bool CanBeCooked()
	{
		return true;
	}		
	
	override bool CanBeCookedOnStick()
	{
		return true;
	}
	
	override bool IsFruit()
	{
		return true;
	}

	override bool CanDecay()
	{
		return true;
	}
	
	override void SetActions()
	{
		super.SetActions();
		AddAction(ActionPlaceEgg);
		AddAction(ActionForceFeed);
		AddAction(ActionEatFruit);
	}
	
	void BBP_Destory()
	{
		//delete object
		GetGame().ObjectDelete(this);
	}
}
