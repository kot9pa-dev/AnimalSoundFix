// Dynamic Configuration Scanner for Animal Ambient Sounds.
// Scans the vanilla CfgVehicles AnimEvents to extract original CfgSoundSets.
// Filters out close-range sounds (e.g. footsteps, bites) and strictly selects
// distant ambient calls based on their CfgSoundShaders max range.

class AnimalSoundData
{
	static const float SCAN_RADIUS = 1000.0;
	static const float MIN_DISTANCE = 150.0;

	static ref map<string, ref array<string>> m_DynamicCachedSets;

	static void Build()
	{
		if (m_DynamicCachedSets)
			return;

		m_DynamicCachedSets = new map<string, ref array<string>>();
	}

	static array<string> ScanAnimalConfig(string className)
	{
		ref array<string> validSets = new array<string>;
		
		string configPath = "CfgVehicles " + className + " AnimEvents Sounds";
		if (!GetGame().ConfigIsExisting(configPath)) return validSets;

		int childCount = GetGame().ConfigGetChildrenCount(configPath);

		Print("==================================================");
		Print("[AnimalSoundFix] Scan configs: " + className);

		for (int i = 0; i < childCount; i++)
		{
			string soundClassName;
			GetGame().ConfigGetChildName(configPath, i, soundClassName);

			string soundSetName;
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

					if (range > MIN_DISTANCE)
					{
						isDistantSound = true;
					}
				}
			}
			
			if (isDistantSound)
			{
				Print("  [+] Accepted: " + soundSetName + " (distance: " + maxRangeFound + "m.)");
				validSets.Insert(soundSetName);
			}
			else
			{
				Print("  [-] Decline: " + soundSetName + " (distance: " + maxRangeFound + "m.)");
			}
		}
		
		Print("==================================================");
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

	static float GetMinDistance()
	{
		return MIN_DISTANCE;
	}

	static float GetQueryRadius()
	{
		return SCAN_RADIUS;
	}
}
