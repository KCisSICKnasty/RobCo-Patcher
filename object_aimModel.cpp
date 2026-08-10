#include "object_aimModel.h"

namespace AIMMODEL
{

struct line_content create_patch_instruction(const std::string& line)
{
	line_content l;

	extractForms(line, "filterByAimModels\\s*=([^:]+)", l.objects);
	extractValueString(line, "aimModelBaseStability\\s*=([^:]+)", l.aimModelBaseStability);
	extractValueString(line, "aimModelConeDecreaseDelayMs\\s*=([^:]+)", l.aimModelConeDecreaseDelayMs);
	extractValueString(line, "aimModelConeDecreasePerSec\\s*=([^:]+)", l.aimModelConeDecreasePerSec);
	extractValueString(line, "aimModelConeIncreasePerShot\\s*=([^:]+)", l.aimModelConeIncreasePerShot);
	extractValueString(line, "aimModelConeSneakMultiplier\\s*=([^:]+)", l.aimModelConeSneakMultiplier);
	extractValueString(line, "aimModelMaxConeDegrees\\s*=([^:]+)", l.aimModelMaxConeDegrees);
	extractValueString(line, "aimModelMinConeDegrees\\s*=([^:]+)", l.aimModelMinConeDegrees);
	extractValueString(line, "aimModelRecoilArcDeg\\s*=([^:]+)", l.aimModelRecoilArcDeg);
	extractValueString(line, "aimModelRecoilArcRotateDeg\\s*=([^:]+)", l.aimModelRecoilArcRotateDeg);
	extractValueString(line, "aimModelRecoilDiminishSightsMult\\s*=([^:]+)", l.aimModelRecoilDiminishSightsMult);
	extractValueString(line, "aimModelRecoilDiminishSpringForce\\s*=([^:]+)", l.aimModelRecoilDiminishSpringForce);
	extractValueString(line, "aimModelRecoilHipMult\\s*=([^:]+)", l.aimModelRecoilHipMult);
	extractValueString(line, "aimModelRecoilMaxDegPerShot\\s*=([^:]+)", l.aimModelRecoilMaxDegPerShot);
	extractValueString(line, "aimModelRecoilMinDegPerShot\\s*=([^:]+)", l.aimModelRecoilMinDegPerShot);
	extractValueString(line, "aimModelRecoilShotsForRunaway\\s*=([^:]+)", l.aimModelRecoilShotsForRunaway);
	extractDataStrings(line, "filterByModNames\\s*=([^:]+)", l.modNames);

	return l;
}

void process_patch_instructions(const std::list<line_content>& tokens)
{
	logger::debug("processing patch instructions");
	const auto dataHandler = RE::TESDataHandler::GetSingleton();
	const auto& objectArray = dataHandler->GetFormArray<RE::BGSAimModel>();
	for (const auto& line : tokens) {

		if (!line.objects.empty()) {
			//logger::info("npc not empty");
			for (const auto& objectstring : line.objects) {
				RE::TESForm* currentform = nullptr;
				RE::BGSAimModel* object = nullptr;

				std::string string_form = objectstring;
				currentform = GetFormFromIdentifier(string_form);
				if (currentform && currentform->formType == RE::ENUM_FORM_ID::kAMDL) {
					object = (RE::BGSAimModel*)currentform;
					if (FormMatchesModNames(object, line.modNames)) {
						patch(line, object);
					}

				}
			}
		}

		if (!line.objects.empty()) {
			continue;
		}

		for (const auto& curobj : objectArray) {
			if (!curobj || curobj->IsDeleted() || !FormMatchesModNames(curobj, line.modNames)) {
				continue;
			}

			bool found = false;




			if (line.objects.empty()) {
				found = true;
			}

			


			if (found) {
				patch(line, curobj);
			}

		}
	}
}

void* readConfig(const std::string& folder)
	{
		char skipChar = '/';
		std::string extension = ".ini";

		DIR* dir;
		struct dirent* ent;
		std::list<std::string> directories{ folder };
		std::string currentFolder;

		while (!directories.empty()) {
			currentFolder = directories.front();
			directories.pop_front();
			if ((dir = opendir(currentFolder.c_str())) != NULL) {
				while ((ent = readdir(dir)) != NULL) {
					if (strcmp(ent->d_name, ".") != 0 && strcmp(ent->d_name, "..") != 0) {
						std::string fullPath = currentFolder + "\\" + ent->d_name;
						struct _stat st;
						if (_stat(fullPath.c_str(), &st) == 0 && (_S_IFDIR & st.st_mode)) {
							directories.push_back(fullPath);
						} else {
							std::string fileName = ent->d_name;
							if (HasIniExtension(fileName)) {
								fileName.resize(fileName.size() - 4);
								const char* modname = fileName.c_str();

								if ((strstr(modname, ".esp") != nullptr || strstr(modname, ".esl") != nullptr || strstr(modname, ".esm") != nullptr)) {
									if (!IsPluginInstalled(modname)) {
										logger::info("************************************************************");
										logger::info(FMT_STRING("{} not found or is not a valid plugin file, skipping config file {}."), modname, fullPath);
										logger::info("************************************************************");
										continue;
									}
								}
								logger::info("************************************************************");
								logger::info(FMT_STRING("Processing config file {}... "), fullPath.c_str());
								logger::info("************************************************************");
								std::string line;
								std::ifstream infile;
								std::list<line_content> tokens;
								infile.open(fullPath);
								while (std::getline(infile, line)) {
									if (line.empty()) {
										continue;
									}
									if (line[0] == skipChar) {
										continue;
									}

									tokens.push_back(create_patch_instruction(line));
								}
								infile.close();
								process_patch_instructions(tokens);
							}
						}
					}
				}
				closedir(dir);
			} else {
				logger::info(FMT_STRING("Couldn't open directory {}."), currentFolder.c_str());
			}
		}
		return nullptr;
	}

	void* patch(const AIMMODEL::line_content& line, RE::BGSAimModel* curobj)
	{
		if (!line.aimModelMinConeDegrees.empty() && line.aimModelMinConeDegrees != "none") {
			try {
				curobj->aimModelData.aimModelMinConeDegrees = std::stof(line.aimModelMinConeDegrees);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelMinConeDegrees {}"), curobj->formID, curobj->aimModelData.aimModelMinConeDegrees);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelMaxConeDegrees.empty() && line.aimModelMaxConeDegrees != "none") {
			try {
				curobj->aimModelData.aimModelMaxConeDegrees = std::stof(line.aimModelMaxConeDegrees);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelMaxConeDegrees {}"), curobj->formID, curobj->aimModelData.aimModelMaxConeDegrees);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelConeIncreasePerShot.empty() && line.aimModelConeIncreasePerShot != "none") {
			try {
				curobj->aimModelData.aimModelConeIncreasePerShot = std::stof(line.aimModelConeIncreasePerShot);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelConeIncreasePerShot {}"), curobj->formID, curobj->aimModelData.aimModelConeIncreasePerShot);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelConeDecreasePerSec.empty() && line.aimModelConeDecreasePerSec != "none") {
			try {
				curobj->aimModelData.aimModelConeDecreasePerSec = std::stof(line.aimModelConeDecreasePerSec);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelConeDecreasePerSec {}"), curobj->formID, curobj->aimModelData.aimModelConeDecreasePerSec);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelConeDecreaseDelayMs.empty() && line.aimModelConeDecreaseDelayMs != "none") {
			try {
				curobj->aimModelData.aimModelConeDecreaseDelayMs = std::stoi(line.aimModelConeDecreaseDelayMs);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelConeDecreaseDelayMs {}"), curobj->formID, curobj->aimModelData.aimModelConeDecreaseDelayMs);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelConeSneakMultiplier.empty() && line.aimModelConeSneakMultiplier != "none") {
			try {
				curobj->aimModelData.aimModelConeSneakMultiplier = std::stof(line.aimModelConeSneakMultiplier);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelConeSneakMultiplier {}"), curobj->formID, curobj->aimModelData.aimModelConeSneakMultiplier);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilArcDeg.empty() && line.aimModelRecoilArcDeg != "none") {
			try {
				curobj->aimModelData.aimModelRecoilArcDeg = std::stof(line.aimModelRecoilArcDeg);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilArcDeg {}"), curobj->formID, curobj->aimModelData.aimModelRecoilArcDeg);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilArcRotateDeg.empty() && line.aimModelRecoilArcRotateDeg != "none") {
			try {
				curobj->aimModelData.aimModelRecoilArcRotateDeg = std::stof(line.aimModelRecoilArcRotateDeg);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilArcRotateDeg {}"), curobj->formID, curobj->aimModelData.aimModelRecoilArcRotateDeg);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilDiminishSightsMult.empty() && line.aimModelRecoilDiminishSightsMult != "none") {
			try {
				curobj->aimModelData.aimModelRecoilDiminishSightsMult = std::stof(line.aimModelRecoilDiminishSightsMult);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilDiminishSightsMult {}"), curobj->formID, curobj->aimModelData.aimModelRecoilDiminishSightsMult);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilDiminishSpringForce.empty() && line.aimModelRecoilDiminishSpringForce != "none") {
			try {
				curobj->aimModelData.aimModelRecoilDiminishSpringForce = std::stof(line.aimModelRecoilDiminishSpringForce);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilDiminishSpringForce {}"), curobj->formID, curobj->aimModelData.aimModelRecoilDiminishSpringForce);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilHipMult.empty() && line.aimModelRecoilHipMult != "none") {
			try {
				curobj->aimModelData.aimModelRecoilHipMult = std::stof(line.aimModelRecoilHipMult);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilHipMult {}"), curobj->formID, curobj->aimModelData.aimModelRecoilHipMult);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilMaxDegPerShot.empty() && line.aimModelRecoilMaxDegPerShot != "none") {
			try {
				curobj->aimModelData.aimModelRecoilMaxDegPerShot = std::stof(line.aimModelRecoilMaxDegPerShot);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilMaxDegPerShot {}"), curobj->formID, curobj->aimModelData.aimModelRecoilMaxDegPerShot);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilMinDegPerShot.empty() && line.aimModelRecoilMinDegPerShot != "none") {
			try {
				curobj->aimModelData.aimModelRecoilMinDegPerShot = std::stof(line.aimModelRecoilMinDegPerShot);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilMinDegPerShot {}"), curobj->formID, curobj->aimModelData.aimModelRecoilMinDegPerShot);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelRecoilShotsForRunaway.empty() && line.aimModelRecoilShotsForRunaway != "none") {
			try {
				curobj->aimModelData.aimModelRecoilShotsForRunaway = std::stoi(line.aimModelRecoilShotsForRunaway);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelRecoilShotsForRunaway {}"), curobj->formID, curobj->aimModelData.aimModelRecoilShotsForRunaway);
			} catch (const std::invalid_argument& e) {
			}
		}

		if (!line.aimModelBaseStability.empty() && line.aimModelBaseStability != "none") {
			try {
				curobj->aimModelData.aimModelBaseStability = std::stof(line.aimModelBaseStability);
				logger::debug(FMT_STRING("aimModel formid: {:08X} changed aimModelBaseStability {}"), curobj->formID, curobj->aimModelData.aimModelBaseStability);
			} catch (const std::invalid_argument& e) {
			}
		}


		//

		return nullptr;
	}

}
