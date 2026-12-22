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

	// The game still triggers some distant calls itself; let the timer know about them.
	override void OnSoundEvent(int event_id, string event_user_string)
	{
		super.OnSoundEvent(event_id, event_user_string);
		if (GetGame() && GetGame().IsClient())
			AnimalSoundFix.OnNativeSound(this, event_id);
	}
}
