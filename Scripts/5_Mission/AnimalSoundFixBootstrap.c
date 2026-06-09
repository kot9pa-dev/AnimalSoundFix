// Client entry point: MissionGameplay only exists on the client, so this both
// starts the scanner and guarantees it never runs server-side.
modded class MissionGameplay
{
	override void OnInit()
	{
		super.OnInit();
		AnimalSoundFix.Start();
	}

	override void OnMissionFinish()
	{
		AnimalSoundFix.Stop();
		super.OnMissionFinish();
	}
}
