// Fyleria Engine
// Copyright (c) 2019 Go Go Gecko Productions. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Internal includes
#include "Application/Application.h"
#include "Application/ApplicationConstants.h"
#include "Window/MainWindow.h"
#include "Scene/SceneTypes.h"
#include "Stat/StatNames.h"
#include "Utility/Logging.h"
#include "Utility/Version.h"

namespace Gecko
{

SafeObject<ManagerSet>& GetManagers()
{
    static SafeObject<ManagerSet> managers;
    return managers;
}

Application::Application()
{
}

Application::~Application()
{
}

String Application::GetName()
{
    // Get name
    return APPLICATION_NAME_LONG;
}

String GetVersion(const String& sVersion)
{
    // Check length
    if(sVersion.size() <= 2)
    {
        return sVersion;
    }

    // Get version
    String sNewVersion = sVersion;
    BoostReplaceAll(sNewVersion, "-dirty", "");
    if(BoostStartsWith(sNewVersion, "v"))
    {
        return "Version " + sNewVersion.substr(1, sNewVersion.size() - 1);
    }
    return "Version " + sNewVersion;
}

String Application::GetVersionShort()
{
    // Get version
    return GetVersion(GetVersionStringShort());
}

String Application::GetVersionLong()
{
    // Get version
    return GetVersion(GetVersionStringLong());
}

void Application::Initialize()
{
    // Check data directory
    CheckDataDirectory();

    // Initialize
    InitializeLogging(APPLICATION_LOGGER_NAME, APPLICATION_LOGGER_LEVEL_MAIN);
    InitializeConfig(APPLICATION_CONFIG_NAME, APPLICATION_CONFIG_FILE);
    InitializeSaves();
    InitializeTrees();
    InitializeWindow();
}

void Application::InitializeForSimulator()
{
    // Check data directory
    CheckDataDirectory();

    // Initialize
    InitializeLogging(APPLICATION_LOGGER_NAME, APPLICATION_LOGGER_LEVEL_MAIN);
    InitializeConfig(APPLICATION_CONFIG_NAME, APPLICATION_CONFIG_FILE);
    InitializeSaves();
    InitializeTrees();
}

void Application::InitializeForTesting()
{
    // Check data directory
    CheckDataDirectory();

    // Initialize
    InitializeLogging(APPLICATION_LOGGER_NAME, APPLICATION_LOGGER_LEVEL_TEST);
    InitializeConfig(APPLICATION_CONFIG_NAME, APPLICATION_CONFIG_FILE);
    InitializeSaves();
    InitializeTrees();
}

void Application::Finalize()
{
    // Finalize
    FinalizeCharacters();
    FinalizeTrees();
    FinalizeLogging();
}

void Application::Run()
{
    do
    {
        // Handle scene
        if(!GetManagers()->GetSceneManager()->GetCurrentSceneID().empty())
        {
            GetManagers()->GetSceneManager()->GetCurrentScene()->Input();
            GetManagers()->GetSceneManager()->GetCurrentScene()->Update();
        }

        // Handle browser main loop
        MainWindow::GetInstance()->GetBrowserEngine()->RunMainLoopIteration(true);
    }
    while(MainWindow::GetInstance()->GetBrowserEngine()->GetIsShuttingDown() == false);
}

void Application::CheckDataDirectory()
{
    // Check data dir
    String sDataDir = GetManagers()->GetFileManager()->GetDataDirectory();
    if(!GetManagers()->GetFileManager()->DoesPathExist(sDataDir))
    {
        throw GeneralError("Unable to find data directory");
    }
}

void Application::InitializeLogging(const String& sLogName, LogLevel eLogLevel)
{
    // Get logging location
    String sLogDir = GetManagers()->GetFileManager()->GetDataLogsDirectory();
    String sLogFile = GetManagers()->GetFileManager()->GetLogFile();

    // Create log folder
    if(!GetManagers()->GetFileManager()->DoesPathExist(sLogDir))
    {
        GetManagers()->GetFileManager()->CreateNewDirectory(sLogDir);
    }

    // Setup logging
    String sFullLogFile = GetManagers()->GetFileManager()->JoinPaths(sLogDir, sLogFile);
    SetupLogging(sLogName, sFullLogFile, eLogLevel);
}

void Application::InitializeConfig(const String& sConfigName, const String& sConfigFile)
{
    // Load config
    LogInfo("Loading config file '{}'", sConfigFile);
    if(!GetManagers()->GetConfigManager()->LoadConfigFromFile(sConfigName, sConfigFile))
    {
        LogInfo("Unable to load config file '{}', creating default", sConfigFile);
        if(!GetManagers()->GetConfigManager()->CreateConfig(sConfigName))
        {
            throw GeneralError("Unable to create default config");
        }
    }

    // Set current config name
    GetManagers()->GetConfigManager()->SetCurrentConfigName(sConfigName);
}

void Application::InitializeSaves()
{
    // Get save dir
    String sSaveDir = GetManagers()->GetFileManager()->GetDataSavesDirectory();

    // Create save dir
    LogInfo("Checking save directory");
    if(!GetManagers()->GetFileManager()->DoesPathExist(sSaveDir))
    {
        LogInfo("Creating save directory");
        GetManagers()->GetFileManager()->CreateNewDirectory(sSaveDir);
    }
}

void Application::InitializeTrees()
{
    // Initialize stat names
    LogInfo("Initializing stat names");
    InitializeAllStatNames();
    LogInfo("Finished initializing stat names");

    // Load skill trees
    LogInfo("Loading skill trees");
    GetManagers()->GetSkillManager()->LoadSkillTreesIntoMemory();
    LogInfo("Finished loading skill trees");

    // Load item trees
    LogInfo("Loading item trees");
    GetManagers()->GetItemManager()->LoadItemTreesIntoMemory();
    LogInfo("Finished loading item trees");
}

void Application::InitializeWindow()
{
    // Get screen dimensions
    Int iWidth = GetManagers()->GetConfigManager()->GetCurrentConfig().GetScreenWidth();
    Int iHeight = GetManagers()->GetConfigManager()->GetCurrentConfig().GetScreenHeight();

    // Initialize window
    LogInfo("Initializing window");
    if(!MainWindow::GetInstance()->GetBrowserEngine()->Init(APPLICATION_NAME_SHORT, iWidth, iHeight, true))
    {
        throw GeneralError("Unable to initialize window");
    }
    LogInfo("Finished initializing window");
}

void Application::FinalizeLogging()
{
    // Shutdown logging
    ShutdownLogging();
}

void Application::FinalizeCharacters()
{
    // Unload characters
    LogInfo("Unloading characters");
    GetManagers()->GetCharacterManager()->UnloadAllCharacters();
    LogInfo("Finished unloading characters");

    // Unload parties
    LogInfo("Unloading parties");
    GetManagers()->GetCharacterPartyManager()->UnloadAllParties();
    LogInfo("Finished unloading parties");
}

void Application::FinalizeTrees()
{
    // Unload skill trees
    LogInfo("Unloading skill trees");
    GetManagers()->GetSkillManager()->UnloadSkillTreesFromMemory();
    LogInfo("Finished unloading skill trees");

    // Unload item trees
    LogInfo("Unloading item trees");
    GetManagers()->GetItemManager()->UnloadItemTreesFromMemory();
    LogInfo("Finished unloading item trees");
}

};
