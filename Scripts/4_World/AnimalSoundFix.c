// Client-side fix for DayZ broken distant ambient animal sounds.
// Walks the live-animal registry (see AnimalRegistry.c) and replays each animal's
// vanilla SoundSet on a timer, because the game triggers these calls too rarely.

class AnimalSoundFix
{
	static ref AnimalSoundFix m_Instance;

	const int TICK_MS = 3000;
	const int FIRST_SPREAD_MS = 30000;
	const int CALL_MIN_MS = 30000;
	const int CALL_MAX_MS = 90000;

	// Live animals known to the client, maintained by modded AnimalBase.
	static ref array<AnimalBase> m_Animals;

	ref map<AnimalBase, int> m_NextCall;
	bool m_Active;

	void AnimalSoundFix()
	{
		m_NextCall = new map<AnimalBase, int>();
		m_Active = false;
	}

	static void RegisterAnimal(AnimalBase a)
	{
		if (!a)
			return;
		if (!m_Animals)
			m_Animals = new array<AnimalBase>();
		if (m_Animals.Find(a) == -1)
			m_Animals.Insert(a);
	}

	static void UnregisterAnimal(AnimalBase a)
	{
		if (!a || !m_Animals)
			return;
		int idx = m_Animals.Find(a);
		if (idx != -1)
			m_Animals.Remove(idx);
		if (m_Instance && m_Instance.m_NextCall)
			m_Instance.m_NextCall.Remove(a);
	}

	// The game played a distant call for this animal, so restart its timer to avoid doubling.
	static void OnNativeSound(AnimalBase a, int eventId)
	{
		if (!a || !m_Instance || !m_Instance.m_Active)
			return;
		if (AnimalSoundData.IsDistantCall(a.GetType(), eventId))
			m_Instance.ScheduleCall(a);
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
		if (m_Animals)
			m_Animals.Clear();
	}

	void ScheduleNext()
	{
		if (!m_Active)
			return;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.Tick, TICK_MS, false);
	}

	void ScheduleCall(AnimalBase a)
	{
		m_NextCall.Set(a, GetGame().GetTime() + Math.RandomIntInclusive(CALL_MIN_MS, CALL_MAX_MS));
	}

	// Builds the SoundObject manually so the engine resolves env variables (forest,
	// interior); a plain PlaySoundOnObject call leaves m_SoundObject null and crashes.
	static AbstractWave PlayVanillaSoundSafe(string soundSetName, vector pos)
	{
		SoundParams params = new SoundParams(soundSetName);
		if (!params.IsValid())
			return null;

		SoundObjectBuilder builder = new SoundObjectBuilder(params);
		builder.AddEnvSoundVariables(pos);

		SoundObject soundObj = builder.BuildSoundObject();
		if (!soundObj)
			return null;

		soundObj.SetPosition(pos);
		return GetGame().GetSoundScene().Play3D(soundObj, builder);
	}

	void Tick()
	{
		if (!m_Active)
			return;

		Man player = GetGame().GetPlayer();
		if (player && player.IsAlive() && m_Animals)
		{
			vector origin = player.GetPosition();
			int now = GetGame().GetTime();

			// Backwards so dead/null entries can be purged in place.
			for (int i = m_Animals.Count() - 1; i >= 0; i--)
			{
				AnimalBase animal = m_Animals[i];

				if (!animal || !animal.IsAlive())
				{
					m_Animals.Remove(i);
					if (animal)
						m_NextCall.Remove(animal);
					continue;
				}

				string type = animal.GetType();
				if (!AnimalSoundData.IsSupported(type))
					continue;

				float dist = vector.Distance(origin, animal.GetPosition());
				if (dist < AnimalSoundData.GetMinDistance())
					continue;

				int nextCall;
				if (m_NextCall.Find(animal, nextCall))
				{
					if (now >= nextCall)
					{
						string soundSet = AnimalSoundData.PickSoundSet(type);
						if (soundSet != "")
							PlayVanillaSoundSafe(soundSet, animal.GetPosition());

						ScheduleCall(animal);
					}
				}
				else
				{
					// Spread first calls so animals don't all vocalize at once.
					m_NextCall.Set(animal, now + Math.RandomIntInclusive(0, FIRST_SPREAD_MS));
				}
			}
		}

		ScheduleNext();
	}
}
