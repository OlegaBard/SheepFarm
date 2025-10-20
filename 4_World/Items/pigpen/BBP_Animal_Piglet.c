/*class BBP_Animal_Piglet extends BBP_Animal_Pig_Tamed
{
	override void EEInit()
	{
		super.EEInit();
        if ( GetGame().IsServer() )
		{
			SetScale(0.4);
		}
		if ( !GetGame().IsMultiplayer() || GetGame().IsClient() )
		{
			SetScale(0.4);
		}
		//SetScale(0.4);
	}
}

class BBPEgg_Test extends ItemBase
{
	override void EEInit()
	{
		super.EEInit();
        if ( GetGame().IsServer() )
		{
			SetScale(8.0);
		}
		if ( !GetGame().IsMultiplayer() || GetGame().IsClient() )
		{
			SetScale(8.0);
		}
		//SetScale(8.0);
	}
}*/
