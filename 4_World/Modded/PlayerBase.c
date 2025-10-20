modded class PlayerBase
{
	protected bool 		m_HasSpawnedHen = true;

	void Init()
	{
		super.Init();
		//Enable/disable chicken breeding
		RegisterNetSyncVariableBool("m_HasSpawnedHen");
	}

	bool HasSpawnedHen()
	{
		return m_HasSpawnedHen;
	}
	void SetSpawnedHen()
	{
		m_HasSpawnedHen = true;
	}
	void ResetSpawnedHen()
	{
		m_HasSpawnedHen = false;
	}

	//Remove chicken breeding limit when killed
	override void EEKilled( Object killer )
	{
		m_HasSpawnedHen = false;
		super.EEKilled( killer );
	}

	//Delete animal sack on loading to prevent burlap duping
	override void OnPlayerLoaded()
	{
		ItemBase itemInHands = GetItemInHands();
		if ( itemInHands && itemInHands.IsAnimalSack() )
		{
			//DropItem(itemInHands);
			itemInHands.NoSpawnSack();
			itemInHands.Delete();
		}
		super.OnPlayerLoaded();
	}

	//Save to database
	override void OnStoreSave( ParamsWriteContext ctx )
	{
		super.OnStoreSave( ctx );
		OnStoreSaveFarmingPlus( ctx );
	}

	void OnStoreSaveFarmingPlus( ParamsWriteContext ctx )
	{		
		ctx.Write( m_HasSpawnedHen );
	}

	//Load from database
	override bool OnStoreLoad( ParamsReadContext ctx, int version )
	{
		if ( !super.OnStoreLoad( ctx, version ) )
			return false;

		if ( !OnStoreLoadFarmingPlus( ctx, version ) )
			return false;

		return true;
	}
	
	bool OnStoreLoadFarmingPlus( ParamsReadContext ctx, int version )
	{
		bool spawned_hen = false;
		if(!ctx.Read( spawned_hen ))
			return false;
		m_HasSpawnedHen = spawned_hen;

		return true;
	}
	
	override void SetActions(out TInputActionMap InputActionMap)
	{	
		super.SetActions(InputActionMap);
		AddAction(ActionRecallAnimal, InputActionMap);
	}
};
