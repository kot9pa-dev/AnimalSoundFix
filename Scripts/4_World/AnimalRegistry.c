// Animals self-register on the client so AnimalSoundFix needs no world scan.
modded class AnimalBase
{
	override void EEInit()
	{
		super.EEInit();
		if (GetGame() && GetGame().IsClient())
			AnimalSoundFix.RegisterAnimal(this);
	}

	override void EEDelete(EntityAI parent)
	{
		if (GetGame() && GetGame().IsClient())
			AnimalSoundFix.UnregisterAnimal(this);
		super.EEDelete(parent);
	}
}
