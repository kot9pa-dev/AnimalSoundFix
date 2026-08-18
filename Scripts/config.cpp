class CfgPatches
{
	class AnimalSoundFix
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Sounds_Effects", "DZ_Sounds_Bliss", "DZ_Scripts", "DZ_Animals", "DZ_Animals_ursus_arctos"};
	};
};

class CfgMods
{
	class AnimalSoundFix
	{
		dir = "AnimalSoundFix";
		name = "AnimalSoundFix";
		credits = "";
		author = "";
		authorID = "0";
		version = "1.1";
		extra = 0;
		type = "mod";
		dependencies[] = {"World", "Mission"};
		class defs
		{
			class worldScriptModule
			{
				files[] = {"AnimalSoundFix/Scripts/4_World"};
			};
			class missionScriptModule
			{
				files[] = {"AnimalSoundFix/Scripts/5_Mission"};
			};
		};
	};
};
