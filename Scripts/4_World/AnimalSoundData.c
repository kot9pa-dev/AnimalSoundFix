// Extracts vanilla ambient SoundSets from CfgVehicles AnimEvents, keeping only
// distant calls (by CfgSoundShaders range) and caching the result per class.

class AnimalSoundData
{
	// Animals closer to the player than this are left to the game.
	static const float MIN_DISTANCE = 100.0;

	// Only sounds audible farther than this count as distant calls. Keep it apart from
	// MIN_DISTANCE: a lower value would let close-range growls and pain sounds in.
	static const float MIN_CALL_RANGE = 150.0;

	static ref map<string, ref array<string>> m_DynamicCachedSets;

	// AnimEvents ids of the same distant calls, used to spot calls the game plays itself.
	static ref map<string, ref array<int>> m_DynamicCachedIds;

	static void Build()
	{
		if (m_DynamicCachedSets)
			return;

		m_DynamicCachedSets = new map<string, ref array<string>>();
		m_DynamicCachedIds = new map<string, ref array<int>>();
	}

	static array<string> ScanAnimalConfig(string className)
	{
		ref array<string> validSets = new array<string>;
		ref array<int> validIds = new array<int>;
		m_DynamicCachedIds.Set(className, validIds);
		
		string configPath = "CfgVehicles " + className + " AnimEvents Sounds";
		if (!GetGame().ConfigIsExisting(configPath)) return validSets;

		int childCount = GetGame().ConfigGetChildrenCount(configPath);

		// Print("==================================================");
		// Print("[AnimalSoundFix] Scan configs: " + className);

		for (int i = 0; i < childCount; i++)
		{
			string soundClassName;
			GetGame().ConfigGetChildName(configPath, i, soundClassName);

			string soundSetName = "";
			string soundSetPath = configPath + " " + soundClassName + " soundSet";
			GetGame().ConfigGetText(soundSetPath, soundSetName);

			string setConfig = "CfgSoundSets " + soundSetName;
			if (!GetGame().ConfigIsExisting(setConfig))
				continue;

			TStringArray shaders = new TStringArray;
			GetGame().ConfigGetTextArray(setConfig + " soundShaders", shaders);
			
			bool isDistantSound = false;
			float maxRangeFound = 0;
			
			foreach (string shader : shaders)
			{
				string shaderPath = "CfgSoundShaders " + shader;
				if (GetGame().ConfigIsExisting(shaderPath))
				{
					float range = GetGame().ConfigGetFloat(shaderPath + " range");
					if (range > maxRangeFound)
						maxRangeFound = range;

					if (range > MIN_CALL_RANGE)
					{
						isDistantSound = true;
					}
				}
			}
			
			if (isDistantSound)
			{
				// Print("  [+] Accepted: " + soundSetName + " (distance: " + maxRangeFound + "m.)");
				validSets.Insert(soundSetName);
				validIds.Insert(GetGame().ConfigGetInt(configPath + " " + soundClassName + " id"));
			}
			// else
			// {
			// 	Print("  [-] Decline: " + soundSetName + " (distance: " + maxRangeFound + "m.)");
			// }
		}
		
		// Print("==================================================");
		return validSets;
	}

	static string PickSoundSet(string cls)
	{
		Build();
		array<string> sets;

		if (m_DynamicCachedSets.Find(cls, sets))
		{
			if (sets.Count() > 0)
				return sets.GetRandomElement();
			return "";
		}
		
		sets = ScanAnimalConfig(cls);
		m_DynamicCachedSets.Set(cls, sets);
		
		if (sets.Count() > 0)
			return sets.GetRandomElement();
			
		return "";
	}

	static bool IsSupported(string cls)
	{
		Build();
			
		array<string> sets;
		if (m_DynamicCachedSets.Find(cls, sets))
			return sets.Count() > 0;
			
		sets = ScanAnimalConfig(cls);
		m_DynamicCachedSets.Set(cls, sets);
		return sets.Count() > 0;
	}

	static bool IsDistantCall(string cls, int eventId)
	{
		if (!IsSupported(cls))
			return false;

		array<int> ids;
		if (!m_DynamicCachedIds.Find(cls, ids))
			return false;

		return ids.Find(eventId) != -1;
	}

	static float GetMinDistance()
	{
		return MIN_DISTANCE;
	}
}
