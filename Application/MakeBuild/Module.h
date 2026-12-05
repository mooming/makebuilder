// Created by mooming.go@gmail.com 2016

#pragma once

#include "BuildConfig.h"
#include "ConfigParser.h"
#include "Directory.h"
#include "File.h"

namespace mb
{
enum class EBuildType : uint8_t
{
	None = 0,
	Ignored,
	HeaderOnly,
	Executable,
	StaticLibrary,
	SharedLibrary,
	ExternalLibrary,
	Max
};

const std::string& BuildTypeToString(EBuildType type);

// This class represent a build module which is also a directory
// under the project base directory.
class Module : public OS::Directory
{
public:
	using TString = std::string;
	using Modules = std::vector<Module>;
	using Strings = std::vector<TString>;

private:
	BuildConfig config;
	TString moduleName;

	OS::Files srcFiles;
	OS::Files objectiveCSrcFiles;
	OS::Files headerFiles;
	OS::Files otherFiles;

	Modules submodules;
	Strings dependencies;
	Strings includePaths;
	Strings libraries;
	Strings linkDirectories;
	Strings frameworks;
	Strings customCMake;

	TString precompileDefinitions;
	TString optimizeLevel;
	TString cStandard;
	TString platformGuard;
	Strings ignoredSubdirectories;
	Strings linkerGroupDependencies;

	EBuildType buildType;
	bool isIncludePath;

public:
	static Module Root(const OS::Directory& dir);
	static Module Submodule(const Module& parent, const OS::Directory& dir);

	~Module() override = default;

	Module(const Module&) = default;
	Module(Module&&) = default;
	Module& operator=(const Module&) = default;
	Module& operator=(Module&&) = default;

	void ReloadConfigFile();
	void ReloadConfigValues();

	bool operator<(const Module& rhs) const
	{
		return moduleName < rhs.moduleName;
	}

	[[nodiscard]] bool HasSourceFileRecursive() const;

	void PrintInfo(const std::string& header) const;
	void PrintSubModules(const TString& header) const;

	[[nodiscard]] auto& GetName() const
	{
		return moduleName;
	}

	[[nodiscard]] auto GetBuildType() const
	{
		return buildType;
	}

	[[nodiscard]] auto IsIncludePath() const
	{
		return isIncludePath;
	}

	[[nodiscard]] auto& GetSourceFiles() const
	{
		return srcFiles;
	}

	[[nodiscard]] auto& GetObjectiveCSourceFiles() const
	{
		return objectiveCSrcFiles;
	}

	[[nodiscard]] auto& GetHeaderFiles() const
	{
		return headerFiles;
	}

	[[nodiscard]] auto& GetSubModules()
	{
		return submodules;
	}

	[[nodiscard]] auto& GetSubModules() const
	{
		return submodules;
	}

	[[nodiscard]] auto& GetDependencies() const
	{
		return dependencies;
	}

	[[nodiscard]] auto& GetLibraries() const
	{
		return libraries;
	}

	[[nodiscard]] auto& GetLinkDirectories() const
	{
		return linkDirectories;
	}

	[[nodiscard]] auto& GetFrameworks() const
	{
		return frameworks;
	}

	[[nodiscard]] auto& GetCustomCMake() const
	{
		return customCMake;
	}

	[[nodiscard]] auto& GetIncludePaths() const
	{
		return includePaths;
	}

	[[nodiscard]] auto& GetPrecompileDefinitions() const
	{
		return precompileDefinitions;
	}

	[[nodiscard]] auto& GetOptimizeLevel() const
	{
		return optimizeLevel;
	}

	[[nodiscard]] auto& GetCStandard() const
	{
		return cStandard;
	}

	[[nodiscard]] auto& GetPlatformGuard() const
	{
		return platformGuard;
	}

	[[nodiscard]] auto& GetIgnoredSubdirectories() const
	{
		return ignoredSubdirectories;
	}

	[[nodiscard]] auto& GetLinkerGroupDependencies() const
	{
		return linkerGroupDependencies;
	}

private:
	Module(const Module* parent, const OS::Directory& dir);

	void CollectFiles();
	void ParseBuildSpecifiers(const OS::Files& files);
	void ParseListFromConfig(const TString& key, Strings& out);
	void Sort();
};
} // namespace mb
