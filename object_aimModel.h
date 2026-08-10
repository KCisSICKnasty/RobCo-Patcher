#ifndef AIMMODEL_H
#define AIMMODEL_H

using namespace std;

#include "PCH.h"
#include "dirent.h"
#include "gameforms.h"
#include "utility.h"
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

namespace AIMMODEL
{
	struct line_content
	{
		std::vector<std::string> objects;
		std::vector<std::string> modNames;
		std::string aimModelMinConeDegrees;
		std::string aimModelMaxConeDegrees;
		std::string aimModelConeIncreasePerShot;
		std::string aimModelConeDecreasePerSec;
		std::string aimModelConeDecreaseDelayMs;
		std::string aimModelConeSneakMultiplier;
		std::string aimModelRecoilArcDeg;
		std::string aimModelRecoilArcRotateDeg;
		std::string aimModelRecoilDiminishSightsMult;
		std::string aimModelRecoilDiminishSpringForce;
		std::string aimModelRecoilHipMult;
		std::string aimModelRecoilMaxDegPerShot;
		std::string aimModelRecoilMinDegPerShot;
		std::string aimModelRecoilShotsForRunaway;
		std::string aimModelBaseStability;


	};

	struct line_content create_patch_instruction(const std::string& line);
	void process_patch_instructions(const std::list<line_content>& tokens);
	void* readConfig(const std::string& folder);
	void* patch(const AIMMODEL::line_content& line, RE::BGSAimModel* curobj);
}

#endif
