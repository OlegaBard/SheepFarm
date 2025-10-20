modded class PluginRecipesManagerBase
{
	override void RegisterRecipies()
	{
		super.RegisterRecipies();
		RegisterRecipe(new BBPCraftCattleGate);
		RegisterRecipe(new BBPCraftChickenFence);
		RegisterRecipe(new BBPCraftChickenCoop);
		RegisterRecipe(new BBPCraftPigPen);
	}	
}
