/*
BodySlide and Outfit Studio
See the included LICENSE file
*/

#include "ProjectUtil.h"
#include "ConfigurationManager.h"
#include "PlatformUtil.h"
#include "StringStuff.h"

#include <wx/dir.h>
#include <wx/filename.h>
#include <wx/stdpaths.h>
#include <wx/utils.h>

std::string ProjectUtil::GetExeDir() {
	return std::string(wxFileName(wxStandardPaths::Get().GetExecutablePath()).GetPath().ToUTF8());
}

std::string ProjectUtil::GetDataDir() {
	wxString envDir;
	if (wxGetEnv("BSOS_APPDIR", &envDir) && !envDir.IsEmpty()) {
		// Strip any trailing separator so callers can keep appending "/name".
		while (envDir.length() > 1 && (envDir.Last() == '/' || envDir.Last() == wxFileName::GetPathSeparator()))
			envDir.RemoveLast();

		return std::string(envDir.ToUTF8());
	}

	return GetExeDir();
}

std::string ProjectUtil::GetProjectPath() {
	std::string projectPath = Config["ProjectPath"];
	std::string appDir = Config["AppDir"];
	std::string gameDataPath = Config["GameDataPath"];

	// First priority: configured ProjectPath (if set)
	if (!projectPath.empty() && wxDir::Exists(projectPath)) {
		return projectPath;
	}

	// Then the app dir, if it has project files
	if (wxDir::Exists(PlatformUtil::ResolveCaseInsensitivePath(appDir + PathSepStr + "SliderSets"))) {
		return appDir;
	}

	// Fallback paths in order of preference
	std::vector<std::string> pathsToCheck;
	pathsToCheck.push_back(gameDataPath + PathSepStr + "CalienteTools" + PathSepStr + "BodySlide");
	pathsToCheck.push_back(gameDataPath + PathSepStr + "Tools" + PathSepStr + "BodySlide");

	// Return first existing path. Resolved rather than compared verbatim: a mod
	// archive extracted on Linux keeps whatever case it was authored with, so
	// the tool directory is as likely to be "calientetools/bodyslide".
	for (const auto& path : pathsToCheck) {
		const std::string resolved = PlatformUtil::ResolveCaseInsensitivePath(path);
		if (wxDir::Exists(resolved)) {
			return resolved;
		}
	}

	// If no path exists, return projectPath if configured, otherwise AppDir
	return !projectPath.empty() ? projectPath : appDir;
}

std::string ProjectUtil::GetProjectSubPath(const std::string& name) {
	return PlatformUtil::ResolveCaseInsensitivePath(GetProjectPath() + PathSepStr + name);
}
