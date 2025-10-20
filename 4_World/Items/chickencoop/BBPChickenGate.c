class BBP_Chicken_Gate : BBP_Door_Metal
{
	void BBP_Destory()
	{
		//delete object
		GetGame().ObjectDelete( this );
	}
}
