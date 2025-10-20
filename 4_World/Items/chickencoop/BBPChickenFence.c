class BBP_Chicken_Fence : ItemBase
{
	#ifdef DAYZ_1_09
    override void OnPlacementComplete( Man player ) 
	{		
		super.OnPlacementComplete( player );
		SetAffectPathgraph( true, false );
		SetSynchDirty();
	}
    #else
	override void OnPlacementComplete( Man player, vector position = "0 0 0", vector orientation = "0 0 0" )
	{		
		super.OnPlacementComplete( player, position, orientation );
		SetAffectPathgraph( true, false );
		SetSynchDirty();
	}
	#endif
	
	//Destroy
	void BBP_Destory()
	{
		//delete object
		GetGame().ObjectDelete( this );
	}
	
	override bool CanPutInCargo( EntityAI parent )
    {
        if( !super.CanPutInCargo(parent) ) {return false;}        
        if ( GetNumberOfItems() == 0)
        {
            return false;
        }
        return false;
    }
    
    override bool CanPutIntoHands(EntityAI parent)
    {
        if( !super.CanPutIntoHands( parent ) )
        {
            return false;
        }
        if ( GetNumberOfItems() == 0 )
        {
            return false;
        }
        return false;
    }
}
