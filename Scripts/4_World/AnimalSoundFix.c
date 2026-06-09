// Client-side dynamic fix for DayZ 1.29 broken distant ambient animal sounds.
// Scans for live animals up to 1000m and dynamically triggers their original vanilla SoundSets.
// Bypasses broken AI animation events for distant frozen animals.
// Uses SoundObjectBuilder to safely calculate environment variables and avoid VM crashes.

class AnimalSoundFix
{
	static ref AnimalSoundFix m_Instance;

	const int TICK_MS = 3000;
	const int FIRST_SPREAD_MS = 30000;
	const int CALL_MIN_MS = 30000;
	const int CALL_MAX_MS = 90000;

	ref map<Object, int> m_NextCall;
	bool m_Active;

	void AnimalSoundFix()
	{
		m_NextCall = new map<Object, int>();
		m_Active = false;
	}

	static void Start()
	{
		if (!GetGame() || !GetGame().IsClient())
			return;
		if (!m_Instance)
			m_Instance = new AnimalSoundFix();
		m_Instance.Begin();
	}

	static void Stop()
	{
		if (m_Instance)
			m_Instance.End();
	}

	void Begin()
	{
		if (m_Active)
			return;
		m_Active = true;
		ScheduleNext();
	}

	void End()
	{
		m_Active = false;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(this.Tick);
		if (m_NextCall)
			m_NextCall.Clear();
	}

	void ScheduleNext()
	{
		if (!m_Active)
			return;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.Tick, TICK_MS, false);
	}

	// Safely plays vanilla SoundSets by constructing the SoundObject manually.
	// This forces the engine to calculate environmental acoustic variables (like forest/interior),
	// preventing the "m_SoundObject is null" crash that occurs with simple PlaySoundOnObject calls.
	static AbstractWave PlayVanillaSoundSafe(string soundSetName, vector pos)
	{
		SoundParams params = new SoundParams(soundSetName);
		if (!params.IsValid()) 
			return null;
		
		SoundObjectBuilder builder = new SoundObjectBuilder(params);
		
		// Forces calculation of environment variables (forest, interior) for complex sound shaders.
		builder.UpdateEnvSoundControllers(pos);
		
		SoundObject soundObj = builder.BuildSoundObject();
		if (!soundObj) 
			return null;
		
		soundObj.SetPosition(pos);
		
		// Play sound with pure vanilla attenuation and volume settings.
		return GetGame().GetSoundScene().Play3D(soundObj, builder);
	}

	void Tick()
	{
		if (!m_Active)
			return;

		Man player = GetGame().GetPlayer();
		if (player && player.IsAlive())
		{
			vector origin = player.GetPosition();
			int now = GetGame().GetTime();

			array<Object> objects = new array<Object>();
			array<CargoBase> proxyCargos = new array<CargoBase>();
			GetGame().GetObjectsAtPosition3D(origin, AnimalSoundData.GetQueryRadius(), objects, proxyCargos);

			map<Object, int> fresh = new map<Object, int>();

			foreach (Object obj : objects)
			{
				AnimalBase animal = AnimalBase.Cast(obj);
				if (!animal || !animal.IsAlive())
					continue;

				string type = animal.GetType();
				if (!AnimalSoundData.IsSupported(type))
					continue;

				float dist = vector.Distance(origin, animal.GetPosition());
				if (dist < AnimalSoundData.GetMinDistance())
					continue;

				string soundSet = AnimalSoundData.PickSoundSet(type);
				if (soundSet == "")
					continue;

				int nextCall;
				if (m_NextCall.Find(animal, nextCall))
				{
					if (now >= nextCall)
					{
						PlayVanillaSoundSafe(soundSet, animal.GetPosition());
						nextCall = now + Math.RandomIntInclusive(CALL_MIN_MS, CALL_MAX_MS);
					}
				}
				else
				{
					nextCall = now + Math.RandomIntInclusive(0, FIRST_SPREAD_MS);
				}

				fresh.Set(animal, nextCall);
			}

			m_NextCall = fresh;
		}

		ScheduleNext();
	}
}
