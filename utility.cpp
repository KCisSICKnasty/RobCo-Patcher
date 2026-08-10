#include "utility.h"
#include <cmath>
#include <limits>
#include <regex>
#include <map>
#include <mutex>
#include <unordered_map>
#include <string>
#include <string_view>

namespace {
	const std::regex& cachedRegex(std::string_view pattern, std::regex::flag_type flags)
	{
		static std::map<std::string, std::regex> cache;
		static std::mutex cacheMutex;
		std::string key = std::to_string(static_cast<unsigned int>(flags));
		key.push_back('\0');
		key.append(pattern);
		std::scoped_lock lock(cacheMutex);
		if (const auto it = cache.find(key); it != cache.end()) {
			return it->second;
		}
		return cache.emplace(key, std::regex(std::string(pattern), flags)).first->second;
	}
}

bool regexSearchParameter(const std::string& line, std::smatch& match, const std::regex& pattern)
{
	auto searchBegin = line.cbegin();
	while (searchBegin != line.cend()) {
		std::smatch candidate;
		if (!std::regex_search(searchBegin, line.cend(), candidate, pattern)) {
			break;
		}

		auto parameterStart = static_cast<std::size_t>(std::distance(line.cbegin(), candidate[0].first));
		while (parameterStart > 0 && std::isspace(static_cast<unsigned char>(line[parameterStart - 1]))) {
			--parameterStart;
		}
		if (parameterStart == 0 || line[parameterStart - 1] == ':') {
			match = std::move(candidate);
			return true;
		}

		if (candidate[0].first == candidate[0].second) {
			if (candidate[0].second == line.cend()) {
				break;
			}
			searchBegin = std::next(candidate[0].second);
		} else {
			searchBegin = candidate[0].second;
		}
	}

	match = std::smatch{};
	return false;
}


//void RemoveOModEntry(RE::BGSMod::Attachment::Mod::Data* a_modData, uint32_t property)
//{
//	int propertiesToRemove = 0;
//
//		if (a_modData) {
//		RE::MemoryManager& mm = RE::MemoryManager::GetSingleton();
//		for (uint32_t i = 0; i < a_modData->propertyModCount; i++) {
//			auto& mod = a_modData->propertyMods[i];
//
//			if (mod.target == property) {
//				++propertiesToRemove;
//				logger::debug(FMT_STRING("propertiesToRemove {}"), propertiesToRemove);
//			}
//		}
//		logger::debug(FMT_STRING("property count {} propertiesToRemove {}"), a_modData->propertyModCount, propertiesToRemove);
//		if (a_modData->propertyModCount > 0 && propertiesToRemove > 0) {
//			auto test = a_modData->propertyMods;
//			RE::BGSMod::Property::Mod* newArray = (RE::BGSMod::Property::Mod*)mm.Allocate(sizeof(RE::BGSMod::Property::Mod*) * (a_modData->propertyModCount - propertiesToRemove), 0, false);
//			for (int i = 0, j = 0; i < a_modData->propertyModCount; ++i) {
//				const auto& kywd = a_modData->propertyMods[i];
//				if (kywd.target != property) {
//					std::memcpy(&newArray[j], &a_modData->propertyMods[i], sizeof(RE::BGSMod::Property::Mod));
//					++j;
//					logger::debug(FMT_STRING("j {}"), j);
//				}
//			}
//			mm.Deallocate(a_modData->propertyMods, false);
//
//			a_modData->propertyMods = newArray;
//			a_modData->propertyModCount - propertiesToRemove;
//		} else {
//			mm.Deallocate(a_modData->propertyMods, false);
//			a_modData->propertyMods = nullptr;
//			a_modData->propertyModCount = 0;
//		}
//	}
//}





std::int32_t getPropertyFromString(std::string text, RE::ENUM_FORM_ID targetFormType)
{
	// Convert input text to lowercase
	std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

	// Define a hash map to map string values to integer values
	static const std::unordered_map<std::string, uint32_t> weaponProperties = {
		{ "speed", 0 }, { "reach", 1 }, { "minrange", 2 }, { "maxrange", 3 }, { "attackdelaysec", 4 },
		{ "outrangedamagemult", 6 }, { "secondarydamage", 7 }, { "criticalchargebonus", 8 }, { "hitbehavior", 9 },
		{ "rank", 10 }, { "ammocapacity", 12 }, { "type", 15 }, { "playeronly", 16 }, { "npcuseammo", 17 },
		{ "charge", 18 }, { "crime", 19 }, { "fixedrange", 20 }, { "effectondeath", 21 }, { "alternaterumble", 22 },
		{ "nonhostile", 23 }, { "ignoreresist", 24 }, { "automatic", 25 }, { "cantdrop", 26 }, { "nonplayable", 27 },
		{ "attackdamage", 28 }, { "value", 29 }, { "weight", 30 }, { "keywords", 31 }, { "aimmodelminconedegrees", 33 },
		{ "aimmodelmaxconedegrees", 34 }, { "aimmodelconeincreasepershot", 35 }, { "aimmodelconedecreasepersec", 36 },
		{ "aimmodelconedecreasedelayms", 37 }, { "aimmodelconesneakmultiplier", 38 }, { "aimmodelrecoildiminishspringforce", 39 },
		{ "aimmodelrecoildiminishsightsmult", 40 }, { "aimmodelrecoilmaxdegpershot", 41 }, { "aimmodelrecoilmindegpershot", 42 },
		{ "aimmodelrecoilhipmult", 43 }, { "aimmodelrecoilshotsforrunaway", 44 }, { "aimmodelrecoilarcdeg", 45 },
		{ "aimmodelrecoilarcrotatedeg", 46 }, { "aimmodelconeironsightsmultiplier", 47 }, { "hasscope", 48 }, { "fovmult", 49 },
		{ "fireseconds", 50 }, { "numprojectiles", 51 }, { "attacksound", 52 }, { "attacksound2d", 53 }, { "attackloop", 54 },
		{ "attackfailsound", 55 }, { "idlesound", 56 }, { "equipsound", 57 }, { "unequipsound", 58 }, { "soundlevel", 59 },
		{ "impactdataset", 60 }, { "ammo", 61 }, { "effect", 62 }, { "enchantments", 65 }, { "aimmodelbasestability", 66 },
		{ "zoomdata", 67 }, { "zoomoverlay", 68 }, { "zoomis", 69 }, { "cameraoffsetx", 70 }, { "cameraoffsety", 71 },
		{ "cameraoffsetz", 72 }, { "equipslot", 73 }, { "soundlevelmult", 74 }, { "npcaddammolist", 75 }, { "reloadspeed", 76 },
		{ "damagetypes", 77 }, { "damagetypevalues", 77 }, { "accuracybonus", 78 }, { "attackactionpointcost", 79 },
		{ "rangedoverrideprojectile", 80 }, { "overrideprojectile", 80 }, { "boltaction", 81 }, { "staggervalue", 82 },
		{ "sightedtransitionseconds", 83 }, { "fullpowerseconds", 84 }, { "holdinputtopower", 85 }, { "repeatablesinglefire", 86 },
		{ "minpowerpershot", 87 }, { "colorremappingindex", 88 }, { "criticaldamagemult", 90 }, { "fastequipsound", 91 },
		{ "disableshells", 92 }, { "chargeattack", 93 }, { "actorvalues", 94 }
	};
	static const std::unordered_map<std::string, uint32_t> armorProperties = {
		{ "blockbashimpactdata", 1 }, { "blockbashmaterial", 2 }, { "keywords", 3 }, { "weight", 4 }, { "value", 5 },
		{ "rating", 6 }, { "index", 7 }, { "damagetypes", 9 }, { "damagetypevalues", 9 }, { "actorvalues", 10 },
		{ "health", 11 }, { "colorremappingindex", 12 }, { "materialswaps", 13 }
	};
	static const std::unordered_map<std::string, uint32_t> npcProperties = {
		{ "forcedinventory", 1 }, { "sxpoffset", 2 }, { "enchantments", 3 }, { "colorremappingindex", 4 }, { "materialswaps", 5 }
	};
	const auto& propertyMap = targetFormType == RE::ENUM_FORM_ID::kARMO ? armorProperties :
		targetFormType == RE::ENUM_FORM_ID::kNPC_ ? npcProperties : weaponProperties;

	// Look up the input text in the hash map
	auto it = propertyMap.find(text);
	if (it != propertyMap.end()) {
		return static_cast<std::int32_t>(it->second);
	} else {
		return -1;
	}
}


template <typename T>
T GetOffset(const void* baseObject, int offset)
{
	return *reinterpret_cast<T*>((uintptr_t)baseObject + offset);
}

bool FormMatchesModNames(const RE::TESForm* form, const std::vector<std::string>& modNames)
{
	if (modNames.empty()) {
		return true;
	}
	if (!form) {
		return false;
	}

	const auto* file = form->GetFile(0);
	if (!file) {
		logger::warn(FMT_STRING("Form {:08X}: filterByModNames cannot be evaluated because GetFile(0) is null"), form->formID);
		return false;
	}

	return std::ranges::any_of(modNames, [&](const auto& modName) {
		return _stricmp(modName.c_str(), file->filename) == 0;
	});
}

RE::TESForm* GetFormFromIdentifier(const std::string& identifier)
{
	// Form identifiers are resolved repeatedly while patch instructions scan
	// large form arrays. Cache both successful and failed lookups for the
	// lifetime of the game session to avoid repeated plugin/ID resolution.
	static std::unordered_map<std::string, RE::TESForm*> formCache;
	if (const auto cached = formCache.find(identifier); cached != formCache.end()) {
		return cached->second;
	}

	auto dataHandler = RE::TESDataHandler::GetSingleton();
	if (!dataHandler) {
		logger::error(FMT_STRING("TESDataHandler is unavailable while resolving form identifier '{}'"), identifier);
		formCache.emplace(identifier, nullptr);
		return nullptr;
	}
	auto delimiter = identifier.find('|');
	if (delimiter != std::string::npos) {
		std::string modName = identifier.substr(0, delimiter);
		std::string modForm = identifier.substr(delimiter + 1);

		auto* mod = dataHandler->LookupModByName(modName.c_str());
		if (mod && mod->compileIndex != -1) {
			uint32_t formID = 0;
		try {
			size_t parsedLength = 0;
			formID = std::stoul(modForm, &parsedLength, 16) & 0xFFFFFF;
			if (parsedLength != modForm.size()) {
				throw std::invalid_argument("trailing characters");
			}
		} catch (const std::exception&) {
				logger::error(FMT_STRING("Invalid form identifier: {}"), identifier);
				formCache.emplace(identifier, nullptr);
				return nullptr;
			}
			if (mod->IsLight()) {
				// ESL
				formID &= 0xFFF;
				formID |= 0xFE << 24;
				formID |= mod->GetSmallFileCompileIndex() << 12;
			} else {
				formID |= mod->GetCompileIndex() << 24;
			}
			auto* form = RE::TESForm::GetFormByID(formID);
			formCache.emplace(identifier, form);
			return form;
		}
	}
	formCache.emplace(identifier, nullptr);
	return nullptr;
}

	bool IsPluginInstalled(const char* name)
{
	auto dataHandler = RE::TESDataHandler::GetSingleton();
	if (!dataHandler) {
		logger::warn("TESDataHandler is unavailable while checking plugin {}", name ? name : "<null>");
		return false;
	}
	auto* modInfo = dataHandler->LookupLoadedModByName(name);
	if (modInfo)
		return true;

	modInfo = dataHandler->LookupLoadedLightModByName(name);
	if (modInfo)
		return true;

	return false;
}

	
int findPositionInArray(const RE::BSTArray<RE::TESForm*>& pArray, RE::TESForm* form)
{
	if (pArray.empty() || !form) {
		return -1;
	}

	for (size_t i = 0; i < pArray.size(); i++) {
		if (pArray[i] == form) {
			return i;
		}
	}

	return -1;
}



bool changeAVIF_NPC(RE::TESNPC* pNPC, RE::ActorValueInfo* pActorValueInfo, float pfValue)
{
	if (!pNPC || !pActorValueInfo) {
		return false;
	}
	if (pNPC->properties) {
		for (size_t i = 0; i < pNPC->properties->size(); i++) {
			if (pNPC->properties[0][i].first && pNPC->properties[0][i].first->formID == pActorValueInfo->formID) {
				pNPC->properties[0][i].second.f = pfValue;
				//logger::info("avif changed!");
				return true;
			}
		}
	} else {
		pNPC->properties = new RE::BSTArray<RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal>>;
	}
	RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal> newTuple;
	newTuple.first = pActorValueInfo;
	newTuple.second.f = pfValue;
	pNPC->properties[0].push_back(newTuple);
	//logger::info("avif added!");
	return true;
}

bool changeAVIF_Race(RE::TESRace* pNPC, RE::ActorValueInfo* pActorValueInfo, float pfValue)
{
	if (!pNPC || !pActorValueInfo) {
		return false;
	}
	if (pNPC->properties) {
	for (size_t i = 0; i < pNPC->properties->size(); i++) {
		if (pNPC->properties[0][i].first && pNPC->properties[0][i].first->formID == pActorValueInfo->formID) {
			pNPC->properties[0][i].second.f = pfValue;
			//logger::info("avif changed!");
			return true;
		}
	}
	} else {
		pNPC->properties = new RE::BSTArray<RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal>>;
	}
	RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal> newTuple;
	newTuple.first = pActorValueInfo;
	newTuple.second.f = pfValue;
	pNPC->properties[0].push_back(newTuple);
	//logger::info("avif added!");
	return true;
}

RE::EffectItem* createNewEffectItem(RE::EffectItem* item, RE::EffectSetting* setting, float magni, int dur, int area) {

	using func_t = decltype(&createNewEffectItem);
	REL::Relocation<func_t> func{ REL::ID(1219158) };
	return func(item, setting, magni, dur, area);


}

bool changeKeyword_TESLevItem(RE::TESLevItem* pNPC, RE::BGSKeyword* pActorValueInfo, float pfValue)
{
	if (!pNPC || !pActorValueInfo) {
		return false;
	}
	if (pNPC->keywordChances) {
		for (size_t i = 0; i < pNPC->keywordChances->size(); i++) {
		if (pNPC->keywordChances[0][i].first && pNPC->keywordChances[0][i].first->formID == pActorValueInfo->formID) {
			pNPC->keywordChances[0][i].second.f = pfValue;
			//logger::info("avif changed!");
			return true;
		}
		}
	} else {
		pNPC->keywordChances = new RE::BSTArray<RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal>>;
	}
	RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal> newTuple;
	newTuple.first = pActorValueInfo;
	newTuple.second.f = pfValue;
	pNPC->keywordChances[0].push_back(newTuple);
	//logger::info("avif added!");
	return true;
}

bool changeDamageType_Weapon(RE::TESObjectWEAP* object, RE::BGSDamageType* type, float pfValue)
{
	if (!object || !type) {
		return false;
	}
	if (object->weaponData.damageTypes) {
		for (size_t i = 0; i < object->weaponData.damageTypes->size(); i++) {
			if (object->weaponData.damageTypes[0][i].first && object->weaponData.damageTypes[0][i].first->formID == type->formID) {
				object->weaponData.damageTypes[0][i].second.i = static_cast<uint32_t>(pfValue);
				return true;
			}
		}
	} else {
		object->weaponData.damageTypes = new RE::BSTArray<RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal>> ;
	}
	RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal> newTuple;
	newTuple.first = type;
	newTuple.second.i = static_cast<uint32_t>(pfValue);

	object->weaponData.damageTypes[0].push_back(newTuple);
	return true;
}

bool eraseDamageType_Weapon(RE::TESObjectWEAP* object, RE::BGSDamageType* type)
{
	if (!object || !type || !object->weaponData.damageTypes) {
		return false;
	}
	if (object->weaponData.damageTypes->size() > 0 && object->weaponData.damageTypes[0].size() > 0) {
	
    // Assuming object->weaponData.damageTypes is your vector
		auto& damageTypes = object->weaponData.damageTypes[0];
		int formIDToMatch = type->formID;  // The formID you want to match

		// Use std::remove_if and std::erase to remove elements based on the condition
		damageTypes.erase(
			std::remove_if(
				damageTypes.begin(),
				damageTypes.end(),
				[&](const RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal>& type) {
					return type.first && type.first->formID == formIDToMatch;
				}),
			damageTypes.end());

		return true;
	}
	return false;
}

bool changeDamageType_Armor(RE::TESObjectARMO* object, RE::BGSDamageType* type, float pfValue)
{
	if (!object || !type) {
		return false;
	}
	if (object->armorData.damageTypes) {
		for (size_t i = 0; i < object->armorData.damageTypes->size(); i++) {
			if (object->armorData.damageTypes[0][i].first && object->armorData.damageTypes[0][i].first->formID == type->formID) {
				object->armorData.damageTypes[0][i].second.i = static_cast<uint32_t>(pfValue);
				return true;
			}
		}
	} else {
		object->armorData.damageTypes = new RE::BSTArray<RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal>>;
	}
	RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal> newTuple;
	newTuple.first = type;
	//newTuple.second.f = pfValue;
	newTuple.second.i = static_cast<uint32_t>(pfValue);

	object->armorData.damageTypes[0].push_back(newTuple);

	return true;
}

bool changeDamageTypeMult_Armor(RE::TESObjectARMO* object, RE::BGSDamageType* type, float pfValue)
{
	if (!object || !type) {
		return false;
	}
	if (object->armorData.damageTypes) {
		for (size_t i = 0; i < object->armorData.damageTypes->size(); i++) {
			if (object->armorData.damageTypes[0][i].first && object->armorData.damageTypes[0][i].first->formID == type->formID) {
				const auto value = static_cast<double>(object->armorData.damageTypes[0][i].second.i) * pfValue;
				if (!std::isfinite(value) || value < 0.0 || value > static_cast<double>((std::numeric_limits<std::uint32_t>::max)())) {
					return false;
				}
				object->armorData.damageTypes[0][i].second.i = static_cast<std::uint32_t>(value);
				return true;
			}
		}
	} 
	return false;
}

//Misc Items

bool hasMISC_Item(RE::TESObjectMISC* pMisc, RE::BGSComponent* component)
{
	if (!pMisc || !component || !pMisc->componentData) {
		return false;
	}
	for (const auto& entry : pMisc->componentData[0]) {
		if (entry.first && entry.first->formID == component->formID) {
			return true;
		}
	}
	return false;
}

bool changeMISC_Item(RE::TESObjectMISC* pMisc, RE::BGSComponent* component, float pfValue)
{
	if (!pMisc || !component) {
		return false;
	}
	if (pMisc->componentData) {
		for (size_t i = 0; i < pMisc->componentData->size(); i++) {
			if (pMisc->componentData[0][i].first && pMisc->componentData[0][i].first->formID == component->formID) {
				pMisc->componentData[0][i].second.f = pfValue;
				//logger::info("avif changed!");
				return true;
			}
		}
	} else {
		pMisc->componentData = new RE::BSTArray<RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal>>;
	}
	RE::BSTTuple<RE::TESForm*, RE::BGSTypedFormValuePair::SharedVal> newTuple;
	newTuple.first = component;
	newTuple.second.f = pfValue;
	pMisc->componentData[0].push_back(newTuple);
	//logger::info("avif added!");
	return true;
}


//template <typename T>
//T* getForm(std::string form) {
//
//	RE::TESForm* currentform = nullptr;
//	currentform = GetFormFromIdentifier(form);
//
//	if (currentform) {
//		return currentform->As<T*>();
//	}
//	return nullptr;
//}

std::string to_string(RE::BIPED_MODEL::BipedObjectSlot slot)
{
	switch (slot) {
	case RE::BIPED_MODEL::BipedObjectSlot::kNone:
		return "None";
	case RE::BIPED_MODEL::BipedObjectSlot::kHairTop:
		return "HairTop";
	case RE::BIPED_MODEL::BipedObjectSlot::kHairlong:
		return "Hairlong";
	case RE::BIPED_MODEL::BipedObjectSlot::kBodyFaceGenHead:
		return "BodyFaceGenHead";
	case RE::BIPED_MODEL::BipedObjectSlot::kBody:
		return "Body";
	case RE::BIPED_MODEL::BipedObjectSlot::kLleftHand:
		return "LleftHand";
	case RE::BIPED_MODEL::BipedObjectSlot::kRightHand:
		return "RightHand";
	case RE::BIPED_MODEL::BipedObjectSlot::kUTorso:
		return "UTorso";
	case RE::BIPED_MODEL::BipedObjectSlot::kULeftArm:
		return "ULeftArm";
	case RE::BIPED_MODEL::BipedObjectSlot::kURrightArm:
		return "URrightArm";
	case RE::BIPED_MODEL::BipedObjectSlot::kULeftLeg:
		return "ULeftLeg";
	case RE::BIPED_MODEL::BipedObjectSlot::kURirghtLeg:
		return "URirghtLeg";
	case RE::BIPED_MODEL::BipedObjectSlot::kATorso:
		return "ATorso";
	case RE::BIPED_MODEL::BipedObjectSlot::kALeftArm:
		return "ALeftArm";
	case RE::BIPED_MODEL::BipedObjectSlot::kARrightArm:
		return "ARrightArm";
	case RE::BIPED_MODEL::BipedObjectSlot::kALeftLeg:
		return "ALeftLeg";
	case RE::BIPED_MODEL::BipedObjectSlot::kARightLeg:
		return "ARightLeg";
	case RE::BIPED_MODEL::BipedObjectSlot::kHeadband:
		return "Headband";
	case RE::BIPED_MODEL::BipedObjectSlot::kEyes:
		return "Eyes";
	case RE::BIPED_MODEL::BipedObjectSlot::kBeard:
		return "Beard";
	case RE::BIPED_MODEL::BipedObjectSlot::kMouth:
		return "Mouth";
	case RE::BIPED_MODEL::BipedObjectSlot::kNeck:
		return "Neck";
	case RE::BIPED_MODEL::BipedObjectSlot::kRing:
		return "Ring";
	case RE::BIPED_MODEL::BipedObjectSlot::kScalp:
		return "Scalp";
	case RE::BIPED_MODEL::BipedObjectSlot::kDecapitation:
		return "Decapitation";
	case RE::BIPED_MODEL::BipedObjectSlot::kUnnamed1:
		return "Unnamed1";
	case RE::BIPED_MODEL::BipedObjectSlot::kUnnamed2:
		return "Unnamed2";
	case RE::BIPED_MODEL::BipedObjectSlot::kUnnamed3:
		return "Unnamed3";
	case RE::BIPED_MODEL::BipedObjectSlot::kUnnamed4:
		return "Unnamed4";
	case RE::BIPED_MODEL::BipedObjectSlot::kUnnamed5:
		return "Unnamed5";
	case RE::BIPED_MODEL::BipedObjectSlot::kShield:
		return "Shield";
	case RE::BIPED_MODEL::BipedObjectSlot::kPipboy:
		return "Pipboy";
	case RE::BIPED_MODEL::BipedObjectSlot::kFX01:
		return "FX01";
	default:
		return "Unknown";
	}
}

RE::BIPED_MODEL::BipedObjectSlot getBipedObjectSlot(int slot)
{
	switch (slot) {
	case 0:
		return RE::BIPED_MODEL::BipedObjectSlot::kHairTop;
	case 1:
		return RE::BIPED_MODEL::BipedObjectSlot::kHairlong;
	case 2:
		return RE::BIPED_MODEL::BipedObjectSlot::kBodyFaceGenHead;
	case 3:
		return RE::BIPED_MODEL::BipedObjectSlot::kBody;
	case 4:
		return RE::BIPED_MODEL::BipedObjectSlot::kLleftHand;
	case 5:
		return RE::BIPED_MODEL::BipedObjectSlot::kRightHand;
	case 6:
		return RE::BIPED_MODEL::BipedObjectSlot::kUTorso;
	case 7:
		return RE::BIPED_MODEL::BipedObjectSlot::kULeftArm;
	case 8:
		return RE::BIPED_MODEL::BipedObjectSlot::kURrightArm;
	case 9:
		return RE::BIPED_MODEL::BipedObjectSlot::kULeftLeg;
	case 10:
		return RE::BIPED_MODEL::BipedObjectSlot::kURirghtLeg;
	case 11:
		return RE::BIPED_MODEL::BipedObjectSlot::kATorso;
	case 12:
		return RE::BIPED_MODEL::BipedObjectSlot::kALeftArm;
	case 13:
		return RE::BIPED_MODEL::BipedObjectSlot::kARrightArm;
	case 14:
		return RE::BIPED_MODEL::BipedObjectSlot::kALeftLeg;
	case 15:
		return RE::BIPED_MODEL::BipedObjectSlot::kARightLeg;
	case 16:
		return RE::BIPED_MODEL::BipedObjectSlot::kHeadband;
	case 17:
		return RE::BIPED_MODEL::BipedObjectSlot::kEyes;
	case 18:
		return RE::BIPED_MODEL::BipedObjectSlot::kBeard;
	case 19:
		return RE::BIPED_MODEL::BipedObjectSlot::kMouth;
	case 20:
		return RE::BIPED_MODEL::BipedObjectSlot::kNeck;
	case 21:
		return RE::BIPED_MODEL::BipedObjectSlot::kRing;
	case 22:
		return RE::BIPED_MODEL::BipedObjectSlot::kScalp;
	case 23:
		return RE::BIPED_MODEL::BipedObjectSlot::kDecapitation;
	case 24:
		return RE::BIPED_MODEL::BipedObjectSlot::kUnnamed1;
	case 25:
		return RE::BIPED_MODEL::BipedObjectSlot::kUnnamed2;
	case 26:
		return RE::BIPED_MODEL::BipedObjectSlot::kUnnamed3;
	case 27:
		return RE::BIPED_MODEL::BipedObjectSlot::kUnnamed4;
	case 28:
		return RE::BIPED_MODEL::BipedObjectSlot::kUnnamed5;
	case 29:
		return RE::BIPED_MODEL::BipedObjectSlot::kShield;
	case 30:
		return RE::BIPED_MODEL::BipedObjectSlot::kPipboy;
	case 31:
		return RE::BIPED_MODEL::BipedObjectSlot::kFX01;
	default:
		return RE::BIPED_MODEL::BipedObjectSlot::kNone;
	}
}



std::string trim(const std::string& str)
{
	size_t first = str.find_first_not_of(' ');
	if (std::string::npos == first) {
		return str;
	}
	size_t last = str.find_last_not_of(' ');
	return str.substr(first, (last - first + 1));
}

std::vector<std::string> splitRelationNumber(const std::string& input)
{
	static const std::regex re(R"(([<>]=?|[<>])\s*(\d+))");
	std::smatch match;
	std::vector<std::string> result;

	if (std::regex_search(input, match, re)) {
		std::string relation_sign = match[1];
		std::string number_str = match[2];
		result.push_back(number_str);
		result.push_back(relation_sign);
	} else if (std::regex_search(input, cachedRegex(R"(\d+)", std::regex::ECMAScript))) {
		result.push_back(input);
	} else {
		result.push_back("none");
	}

	return result;
}

std::string toLowerCase(std::string pString) {
	std::string lowercasepString = pString;
	std::transform(lowercasepString.begin(), lowercasepString.end(), lowercasepString.begin(), [](unsigned char c) { return std::tolower(c); });

	return lowercasepString;
}

int getRandomNumberCustom(int min, int max) {
	if (min > max) {
		std::swap(min, max);
	}
	thread_local std::mt19937 gen{ std::random_device{}() };
	std::uniform_int_distribution<> distribution(min, max);  // Generates random integers in the range [1, 100]

	return distribution(gen);

}

int getRandomNumber()
{
	thread_local std::mt19937 gen{ std::random_device{}() };
	std::uniform_int_distribution<> distribution(1, 100);  // Generates random integers in the range [1, 100]

	return distribution(gen);
}

bool HasIniExtension(const std::string& fileName)
{
	constexpr std::string_view extension = ".ini";
	return fileName.size() >= extension.size() &&
		toLowerCase(fileName.substr(fileName.size() - extension.size())) == extension;
}

float getRandomFloat(float min, float max)
{
	if (min > max) {
		std::swap(min, max);
	}
	thread_local std::mt19937 gen{ std::random_device{}() };
	std::uniform_real_distribution<float> distribution(min, max);
	return distribution(gen);
}


////extract functions
//// Function to extract data from a line using a regex pattern
//void extractData(const std::string& line, const std::string& pattern, std::vector<std::string>& destination)
//{
//	std::regex regex_pattern(pattern, std::regex::icase);
//	std::smatch match;
//	std::regex_search(line, match, regex_pattern);
//
//	std::shared_ptr<std::vector<std::string>> data = std::make_shared<std::vector<std::string>>();
//	if (!match.empty() && !match[1].str().empty()) {
//		std::string data_str = match[1];
//		std::regex list_regex("[^,]+[ ]*[|][ ]*[a-zA-Z0-9]{1,8}", std::regex::icase);
//		std::sregex_iterator iterator(data_str.begin(), data_str.end(), list_regex);
//		std::sregex_iterator end;
//
//		while (iterator != end) {
//			std::string tempVar = (*iterator)[0].str();
//			tempVar.erase(tempVar.begin(), std::find_if_not(tempVar.begin(), tempVar.end(), ::isspace));
//			tempVar.erase(std::find_if_not(tempVar.rbegin(), tempVar.rend(), ::isspace).base(), tempVar.end());
//
//			if (tempVar != "none") {
//				(*data).push_back(tempVar);
//			}
//			++iterator;
//		}
//	}
//
//	destination = (*data);
//}

//extract functions
// Function to extract data from a line using a regex pattern
void extractForms(const std::string& line, const std::string& pattern, std::vector<std::string>& destination)
{
	const auto& regex_pattern = cachedRegex(pattern, std::regex::icase);
	std::smatch match;

	// Find all matches in the input line
	regexSearchParameter(line, match, regex_pattern);

	if (!match.empty() && !match[1].str().empty()) {
		std::string data_str = match[1];

		// Check if data_str contains "|"
		const auto& list_regex = cachedRegex("[^,]+", std::regex::icase);
		std::sregex_iterator iterator(data_str.begin(), data_str.end(), list_regex);
		std::sregex_iterator end;

		while (iterator != end) {
			std::string tempVar = (*iterator)[0].str();
			tempVar.erase(tempVar.begin(), std::find_if_not(tempVar.begin(), tempVar.end(), ::isspace));
			tempVar.erase(std::find_if_not(tempVar.rbegin(), tempVar.rend(), ::isspace).base(), tempVar.end());

			if (tempVar != "none") {
				destination.push_back(tempVar);
			}
			++iterator;
		}
	}
}

void extractDataStrings(const std::string& line, const std::string& pattern, std::vector<std::string>& destination)
{
	const auto& regex_pattern = cachedRegex(pattern, std::regex::icase);
	std::smatch match;
	regexSearchParameter(line, match, regex_pattern);

	std::shared_ptr<std::vector<std::string>> data = std::make_shared<std::vector<std::string>>();
	if (!match.empty() && !match[1].str().empty()) {
		std::string data_str = match[1];
		const auto& list_regex = cachedRegex("[^,]+", std::regex::icase);
		std::sregex_iterator iterator(data_str.begin(), data_str.end(), list_regex);
		std::sregex_iterator end;

		while (iterator != end) {
			std::string tempVar = (*iterator)[0].str();
			tempVar.erase(tempVar.begin(), std::find_if_not(tempVar.begin(), tempVar.end(), ::isspace));
			tempVar.erase(std::find_if_not(tempVar.rbegin(), tempVar.rend(), ::isspace).base(), tempVar.end());

			if (tempVar != "none") {
				(*data).push_back(tempVar);
			}
			++iterator;
		}
	}

	destination = (*data);
}

void extractMultiDataString(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<std::string>& pcMultFlag_min_values, std::vector<std::string>& pcMultFlag_max_values)
{
	const auto& pcMultFlag_regex = cachedRegex(pattern, std::regex::icase);
	std::smatch pcMultFlag_match;
	regexSearchParameter(line, pcMultFlag_match, pcMultFlag_regex);

	if (!pcMultFlag_match.empty() && !pcMultFlag_match[1].str().empty()) {
		std::string pcMultFlag_str = pcMultFlag_match[1];
	const auto& pcMultFlag_list_regex = cachedRegex("(\\w+)\\s*=\\s*([\\d.]+)(?:\\s*~\\s*([\\d.]+))?", std::regex::icase);

		std::sregex_iterator pcMultFlag_iterator(pcMultFlag_str.begin(), pcMultFlag_str.end(), pcMultFlag_list_regex);
		std::sregex_iterator pcMultFlag_end;

		while (pcMultFlag_iterator != pcMultFlag_end) {
			std::string avif = (*pcMultFlag_iterator)[1].str();
			avif.erase(avif.begin(), std::find_if_not(avif.begin(), avif.end(), ::isspace));
			avif.erase(std::find_if_not(avif.rbegin(), avif.rend(), ::isspace).base(), avif.end());

			if (avif == "none") {
				break;
			}

			pcMultFlag.push_back(avif);
			pcMultFlag_min_values.push_back((*pcMultFlag_iterator)[2]);
			pcMultFlag_max_values.push_back((*pcMultFlag_iterator)[3] != "" ? (*pcMultFlag_iterator)[3] : (*pcMultFlag_iterator)[2]);

			++pcMultFlag_iterator;
		}
	}
}

void extractMultiDataInt(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<int>& pcMultFlag_min_values, std::vector<int>& pcMultFlag_max_values)
{
	const auto& pcMultFlag_regex = cachedRegex(pattern, std::regex::icase);
	std::smatch pcMultFlag_match;
	regexSearchParameter(line, pcMultFlag_match, pcMultFlag_regex);

	if (!pcMultFlag_match.empty() && !pcMultFlag_match[1].str().empty()) {
		std::string pcMultFlag_str = pcMultFlag_match[1];
	const auto& pcMultFlag_list_regex = cachedRegex("(\\w+)\\s*=\\s*([\\d.]+)(?:\\s*~\\s*([\\d.]+))?", std::regex::icase);

		std::sregex_iterator pcMultFlag_iterator(pcMultFlag_str.begin(), pcMultFlag_str.end(), pcMultFlag_list_regex);
		std::sregex_iterator pcMultFlag_end;

		while (pcMultFlag_iterator != pcMultFlag_end) {
			std::string avif = (*pcMultFlag_iterator)[1].str();
			avif.erase(avif.begin(), std::find_if_not(avif.begin(), avif.end(), ::isspace));
			avif.erase(std::find_if_not(avif.rbegin(), avif.rend(), ::isspace).base(), avif.end());

			if (avif == "none") {
				break;
			}

			pcMultFlag.push_back(avif);
			pcMultFlag_min_values.push_back(std::stoi((*pcMultFlag_iterator)[2]));
			pcMultFlag_max_values.push_back((*pcMultFlag_iterator)[3] != "" ? std::stoi((*pcMultFlag_iterator)[3]) : std::stoi((*pcMultFlag_iterator)[2]));

			++pcMultFlag_iterator;
		}
	}
}

void extractMultiDataFloat(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<float>& pcMultFlag_min_values, std::vector<float>& pcMultFlag_max_values)
{
	const auto& pcMultFlag_regex = cachedRegex(pattern, std::regex::icase);
	std::smatch pcMultFlag_match;
	regexSearchParameter(line, pcMultFlag_match, pcMultFlag_regex);

	if (!pcMultFlag_match.empty() && !pcMultFlag_match[1].str().empty()) {
		std::string pcMultFlag_str = pcMultFlag_match[1];
	const auto& pcMultFlag_list_regex = cachedRegex("(\\w+)\\s*=\\s*([\\d.]+)(?:\\s*~\\s*([\\d.]+))?", std::regex::icase);

		std::sregex_iterator pcMultFlag_iterator(pcMultFlag_str.begin(), pcMultFlag_str.end(), pcMultFlag_list_regex);
		std::sregex_iterator pcMultFlag_end;

		while (pcMultFlag_iterator != pcMultFlag_end) {
			std::string avif = (*pcMultFlag_iterator)[1].str();
			avif.erase(avif.begin(), std::find_if_not(avif.begin(), avif.end(), ::isspace));
			avif.erase(std::find_if_not(avif.rbegin(), avif.rend(), ::isspace).base(), avif.end());

			if (avif == "none") {
				break;
			}

			pcMultFlag.push_back(avif);
			pcMultFlag_min_values.push_back(std::stof((*pcMultFlag_iterator)[2]));
			pcMultFlag_max_values.push_back((*pcMultFlag_iterator)[3] != "" ? std::stof((*pcMultFlag_iterator)[3]) : std::stof((*pcMultFlag_iterator)[2]));

			++pcMultFlag_iterator;
		}
	}
}

void extractMultiDataFormsFloat(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<float>& pcMultFlag_min_values, std::vector<float>& pcMultFlag_max_values)
{
	const auto& pcMultFlag_regex = cachedRegex(pattern, std::regex::icase);
	std::smatch pcMultFlag_match;
	regexSearchParameter(line, pcMultFlag_match, pcMultFlag_regex);

	if (!pcMultFlag_match.empty() && !pcMultFlag_match[1].str().empty()) {
		std::string pcMultFlag_str = pcMultFlag_match[1];
	const auto& pcMultFlag_list_regex = cachedRegex("([^,]+[ ]*[|][ ]*[a-zA-Z0-9]{1,8})\\s*=\\s*([\\d.]+)(?:\\s*~\\s*([\\d.]+))?", std::regex::icase);

		std::sregex_iterator pcMultFlag_iterator(pcMultFlag_str.begin(), pcMultFlag_str.end(), pcMultFlag_list_regex);
		std::sregex_iterator pcMultFlag_end;

		while (pcMultFlag_iterator != pcMultFlag_end) {
			std::string avif = (*pcMultFlag_iterator)[1].str();
			avif.erase(avif.begin(), std::find_if_not(avif.begin(), avif.end(), ::isspace));
			avif.erase(std::find_if_not(avif.rbegin(), avif.rend(), ::isspace).base(), avif.end());

			if (avif == "none") {
				break;
			}

			pcMultFlag.push_back(avif);
			pcMultFlag_min_values.push_back(std::stof((*pcMultFlag_iterator)[2]));
			pcMultFlag_max_values.push_back((*pcMultFlag_iterator)[3] != "" ? std::stof((*pcMultFlag_iterator)[3]) : std::stof((*pcMultFlag_iterator)[2]));

			++pcMultFlag_iterator;
		}
	}
}

void extractValueString(const std::string& line, const std::string& regex_pattern_str, std::string& target_value)
{
	const auto& regex_pattern = cachedRegex(regex_pattern_str, std::regex::icase);
	std::smatch match;
	regexSearchParameter(line, match, regex_pattern);

	if (match.empty() || match[1].str().empty()) {
		target_value = "none";
	} else {
		std::string value = match[1].str();

		// Remove leading whitespaces
		value.erase(value.begin(), std::find_if_not(value.begin(), value.end(), ::isspace));

		// Remove trailing whitespaces
		value.erase(std::find_if_not(value.rbegin(), value.rend(), ::isspace).base(), value.end());

		target_value = value;
	}
}




void extractStrings(const std::string& line, const std::string& pattern, std::vector<std::string>& destination)
{
	const auto& regex_pattern = cachedRegex(pattern, std::regex::icase);
	std::smatch match;
	regexSearchParameter(line, match, regex_pattern);

	std::shared_ptr<std::vector<std::string>> data = std::make_shared<std::vector<std::string>>();
	if (!match.empty() && !match[1].str().empty()) {
		std::string data_str = match[1];
		const auto& list_regex = cachedRegex("[^,]+", std::regex::icase);
		std::sregex_iterator iterator(data_str.begin(), data_str.end(), list_regex);
		std::sregex_iterator end;

		while (iterator != end) {
			std::string tempVar = (*iterator)[0].str();
			tempVar.erase(tempVar.begin(), std::find_if_not(tempVar.begin(), tempVar.end(), ::isspace));
			tempVar.erase(std::find_if_not(tempVar.rbegin(), tempVar.rend(), ::isspace).base(), tempVar.end());

			if (tempVar != "none") {
				(*data).push_back(tempVar);
			}
			++iterator;
		}
	}

	destination = (*data);
}

void extractMultiFormsString(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<std::string>& pcMultFlag_min_values, std::vector<std::string>& pcMultFlag_max_values)
{
	const auto& pcMultFlag_regex = cachedRegex(pattern, std::regex::icase);
	std::smatch pcMultFlag_match;
	regexSearchParameter(line, pcMultFlag_match, pcMultFlag_regex);

	if (!pcMultFlag_match.empty() && !pcMultFlag_match[1].str().empty()) {
		std::string pcMultFlag_str = pcMultFlag_match[1];
	const auto& pcMultFlag_list_regex = cachedRegex("(\\w+)\\s*=\\s*([\\d.]+)(?:\\s*~\\s*([\\d.]+))?", std::regex::icase);

		std::sregex_iterator pcMultFlag_iterator(pcMultFlag_str.begin(), pcMultFlag_str.end(), pcMultFlag_list_regex);
		std::sregex_iterator pcMultFlag_end;

		while (pcMultFlag_iterator != pcMultFlag_end) {
			std::string avif = (*pcMultFlag_iterator)[1].str();
			avif.erase(avif.begin(), std::find_if_not(avif.begin(), avif.end(), ::isspace));
			avif.erase(std::find_if_not(avif.rbegin(), avif.rend(), ::isspace).base(), avif.end());

			if (avif == "none") {
				break;
			}

			pcMultFlag.push_back(avif);
			pcMultFlag_min_values.push_back((*pcMultFlag_iterator)[2]);
			pcMultFlag_max_values.push_back((*pcMultFlag_iterator)[3] != "" ? (*pcMultFlag_iterator)[3] : (*pcMultFlag_iterator)[2]);

			++pcMultFlag_iterator;
		}
	}
}

void extractMultiFormsInt(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<int>& pcMultFlag_min_values, std::vector<int>& pcMultFlag_max_values)
{
	const auto& pcMultFlag_regex = cachedRegex(pattern, std::regex::icase);
	std::smatch pcMultFlag_match;
	regexSearchParameter(line, pcMultFlag_match, pcMultFlag_regex);

	if (!pcMultFlag_match.empty() && !pcMultFlag_match[1].str().empty()) {
		std::string pcMultFlag_str = pcMultFlag_match[1];
	const auto& pcMultFlag_list_regex = cachedRegex("(\\w+)\\s*=\\s*([\\d.]+)(?:\\s*~\\s*([\\d.]+))?", std::regex::icase);

		std::sregex_iterator pcMultFlag_iterator(pcMultFlag_str.begin(), pcMultFlag_str.end(), pcMultFlag_list_regex);
		std::sregex_iterator pcMultFlag_end;

		while (pcMultFlag_iterator != pcMultFlag_end) {
			std::string avif = (*pcMultFlag_iterator)[1].str();
			avif.erase(avif.begin(), std::find_if_not(avif.begin(), avif.end(), ::isspace));
			avif.erase(std::find_if_not(avif.rbegin(), avif.rend(), ::isspace).base(), avif.end());

			if (avif == "none") {
				break;
			}

			pcMultFlag.push_back(avif);
			pcMultFlag_min_values.push_back(std::stoi((*pcMultFlag_iterator)[2]));
			pcMultFlag_max_values.push_back((*pcMultFlag_iterator)[3] != "" ? std::stoi((*pcMultFlag_iterator)[3]) : std::stoi((*pcMultFlag_iterator)[2]));

			++pcMultFlag_iterator;
		}
	}
}

void extractMultiFormsFloat(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<float>& pcMultFlag_min_values, std::vector<float>& pcMultFlag_max_values)
{
	const auto& pcMultFlag_regex = cachedRegex(pattern, std::regex::icase);
	std::smatch pcMultFlag_match;
	regexSearchParameter(line, pcMultFlag_match, pcMultFlag_regex);

	if (!pcMultFlag_match.empty() && !pcMultFlag_match[1].str().empty()) {
		std::string pcMultFlag_str = pcMultFlag_match[1];
	const auto& pcMultFlag_list_regex = cachedRegex("(\\w+)\\s*=\\s*([\\d.]+)(?:\\s*~\\s*([\\d.]+))?", std::regex::icase);

		std::sregex_iterator pcMultFlag_iterator(pcMultFlag_str.begin(), pcMultFlag_str.end(), pcMultFlag_list_regex);
		std::sregex_iterator pcMultFlag_end;

		while (pcMultFlag_iterator != pcMultFlag_end) {
			std::string avif = (*pcMultFlag_iterator)[1].str();
			avif.erase(avif.begin(), std::find_if_not(avif.begin(), avif.end(), ::isspace));
			avif.erase(std::find_if_not(avif.rbegin(), avif.rend(), ::isspace).base(), avif.end());

			if (avif == "none") {
				break;
			}

			pcMultFlag.push_back(avif);
			pcMultFlag_min_values.push_back(std::stof((*pcMultFlag_iterator)[2]));
			pcMultFlag_max_values.push_back((*pcMultFlag_iterator)[3] != "" ? std::stof((*pcMultFlag_iterator)[3]) : std::stof((*pcMultFlag_iterator)[2]));

			++pcMultFlag_iterator;
		}
	}
}

//void extractValueString(const std::string& line, const std::string& regex_pattern_str, std::string& target_value)
//{
//	std::regex regex_pattern(regex_pattern_str);
//	std::smatch match;
//	std::regex_search(line, match, regex_pattern);
//
//	if (match.empty() || match[1].str().empty()) {
//		target_value = "none";
//	} else {
//		std::string value = match[1].str();
//
//		// Remove leading whitespaces
//		value.erase(value.begin(), std::find_if_not(value.begin(), value.end(), ::isspace));
//
//		// Remove trailing whitespaces
//		value.erase(std::find_if_not(value.rbegin(), value.rend(), ::isspace).base(), value.end());
//		target_value = value;
//	}
//}

void extractToArr2D(const std::string& line, const std::string& regex_pattern_str, std::vector<std::vector<std::string>>& target_value)
{
	const auto& regex_pattern = cachedRegex(regex_pattern_str, std::regex::icase);
	std::smatch match;
	regexSearchParameter(line, match, regex_pattern);
	std::vector<std::string> arr;

	if (match.empty() || match[1].str().empty()) {
		// Empty
	} else {
		std::string valueLine = match[1].str();
		//logger::debug("valueLine {}", valueLine);
		// Exclude the part after "=" from the first string
		size_t startPos = valueLine.find("=") + 1;
		size_t pos = 0;
		std::string token;
		while ((pos = valueLine.find(",", startPos)) != std::string::npos) {
			token = valueLine.substr(startPos, pos - startPos);
			token = trim(token);
			arr.push_back(token);
			startPos = pos + 1;
		}
		token = valueLine.substr(startPos);
		token = trim(token);
		arr.push_back(token);

		std::vector<std::vector<std::string>> arr2D(arr.size());

		for (int i = 0; i < arr.size(); i++) {
			std::vector<std::string> splitArr;
			size_t innerPos = 0;
			std::string innerToken;
			while ((innerPos = arr[i].find("~")) != std::string::npos) {
				innerToken = arr[i].substr(0, innerPos);
				innerToken = trim(innerToken);
				splitArr.push_back(innerToken);
				arr[i].erase(0, innerPos + 1);
			}
			innerToken = arr[i];
			innerToken = trim(innerToken);
			splitArr.push_back(innerToken);
			arr2D[i] = splitArr;
		}
		target_value = arr2D;
	}
}
