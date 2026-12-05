// Created by mooming.go@gmail.com 2016

#pragma once

#include <string>
#include <vector>
#include "File.h"

namespace OS
{
class Directory
{
	using Dirs = std::vector<Directory>;

private:
	std::string path;
	Files fileList;
	Dirs dirList;

public:
	Directory(const char* path);
	virtual ~Directory() = default;

	Directory(const Directory&) = default;
	Directory(Directory&&) = default;
	Directory& operator=(const Directory&) = default;
	Directory& operator=(Directory&&) = default;

	const Files& FileList() const
	{
		return fileList;
	}

	const Dirs& DirList() const
	{
		return dirList;
	}

	const std::string& GetPath() const
	{
		return path;
	}
};

using Dirs = std::vector<Directory>;
} // namespace OS
