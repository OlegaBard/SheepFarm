modded class BurlapSack
{
	override void SetActions() 
	{
		super.SetActions();
		AddAction(ActionCatchChicken);
		AddAction(ActionCatchPig);
	}
	
	void BBP_Destory()
	{
		//delete object
		GetGame().ObjectDelete( this );
	}
}
