#ifndef UTILITY
#define UTILITY

using namespace std;


#include <string>
#include <regex>
#include "PCH.h"
#include "RE/Bethesda/TESForms.h"



bool IsPluginInstalled(const char* name);

std::string to_string(RE::BIPED_MODEL::BipedObjectSlot slot);

//template <typename T>
//T* getForm(std::string form);
void RemoveOModEntry(RE::BGSMod::Attachment::Mod::Data* a_modData, uint32_t property);
std::int32_t getPropertyFromString(std::string text, RE::ENUM_FORM_ID targetFormType = RE::ENUM_FORM_ID::kWEAP);
int findPositionInArray(const RE::BSTArray<RE::TESForm*>& pArray, RE::TESForm* form);
bool changeAVIF_NPC(RE::TESNPC* pNPC, RE::ActorValueInfo* pActorValueInfo, float pfValue);
bool changeAVIF_Race(RE::TESRace* pNPC, RE::ActorValueInfo* pActorValueInfo, float pfValue);
bool changeDamageType_Weapon(RE::TESObjectWEAP* object, RE::BGSDamageType* type, float pfValue);
bool changeDamageType_Armor(RE::TESObjectARMO* object, RE::BGSDamageType* type, float pfValue);
bool changeDamageTypeMult_Armor(RE::TESObjectARMO* object, RE::BGSDamageType* type, float pfValue);
bool changeKeyword_TESLevItem(RE::TESLevItem* pNPC, RE::BGSKeyword* pActorValueInfo, float pfValue);
bool eraseDamageType_Weapon(RE::TESObjectWEAP* object, RE::BGSDamageType* type);
	RE::EffectItem* createNewEffectItem(RE::EffectItem* item, RE::EffectSetting* setting, float magni, int dur, int area);
std::vector<std::string> splitRelationNumber(const std::string& input);
std::string trim(const std::string& str);
RE::BIPED_MODEL::BipedObjectSlot getBipedObjectSlot(int slot);
int getRandomNumberCustom(int min, int max);
int getRandomNumber();
float getRandomFloat(float min, float max);

template <typename T>
T GetOffset(const void* baseObject, int offset);

RE::TESForm* GetFormFromIdentifier(const std::string& identifier);
bool FormMatchesModNames(const RE::TESForm* form, const std::vector<std::string>& modNames);
std::string toLowerCase(std::string pString);
bool HasIniExtension(const std::string& fileName);
bool regexSearchParameter(const std::string& line, std::smatch& match, const std::regex& pattern);
void extractForms(const std::string& line, const std::string& pattern, std::vector<std::string>& destination);
void extractStrings(const std::string& line, const std::string& pattern, std::vector<std::string>& destination);
void extractMultiFormsInt(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag, std::vector<int>& pcMultFlag_min_values, std::vector<int>& pcMultFlag_max_values);
void extractMultiFormsFloat(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag, std::vector<float>& pcMultFlag_min_values, std::vector<float>& pcMultFlag_max_values);
void extractMultiFormsString(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<std::string>& pcMultFlag_min_values, std::vector<std::string>& pcMultFlag_max_values);
void extractValueString(const std::string& line, const std::string& regex_pattern_str, std::string& target_value);
void extractDataStrings(const std::string& line, const std::string& pattern, std::vector<std::string>& destination);
void extractToArr2D(const std::string& line, const std::string& regex_pattern_str, std::vector<std::vector<std::string>>& target_value);

void extractMultiDataFormsFloat(const std::string& line, const std::string& pattern, std::vector<std::string>& pcMultFlag,
	std::vector<float>& pcMultFlag_min_values, std::vector<float>& pcMultFlag_max_values);
//void extractData(const std::string& line, const std::string& pattern, std::vector<std::string>& destination);


#endif
