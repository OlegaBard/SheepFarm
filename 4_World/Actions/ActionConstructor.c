//OUR CONSTANT THROUGHOUT BUILDING (Use +,-,*,/ to adjust the time.)
static const int BBP_BASE_TIME = 5; 				//CONSTRUCTION
static const int BBP_BASE_TIME_DESTRUCTION = 1200; 	//DESTRUCTION   

modded class ActionConstructor 
{
    override void RegisterActions(TTypenameArray actions)
    {
        super.RegisterActions(actions);
		//CHICKEN COOP
		actions.Insert(ActionCatchChicken);
		actions.Insert(ActionCatchPig);
		actions.Insert(ActionRemoveChickenFence);
		actions.Insert(ActionRemoveChickenGate);
		actions.Insert(ActionRemoveChickenCoop1);
		actions.Insert(ActionRemoveChickenCoop2);
		actions.Insert(ActionRemoveChickenCoop3);
		actions.Insert(ActionUpgradeChickenCoop1);
		actions.Insert(ActionUpgradeChickenCoop2);
		actions.Insert(ActionUpgradeChickenCoop3);
		actions.Insert(ActionPlaceEgg);
		actions.Insert(ActionFeedChicken);
		actions.Insert(ActionFeedPig);
		actions.Insert(ActionRemoveChickenCoopBase);
		actions.Insert(ActionRemovePigPen);
		actions.Insert(ActionRecallAnimal);
    }
}
