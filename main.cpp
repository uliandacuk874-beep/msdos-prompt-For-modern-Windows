#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <sstream>

struct File {
    std::string name;
    std::string content;
    std::string date;
    std::string time;
};

struct Directory {
    std::string name;
    Directory* parent;
    std::map<std::string, Directory*> subdirs;
    std::map<std::string, File> files;

    Directory(std::string n, Directory* p = nullptr) : name(n), parent(p) {}
};

std::string toUpper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t");
    return str.substr(first, (last - first + 1));
}

std::string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << (ltm->tm_mon + 1) << "-"
        << std::setfill('0') << std::setw(2) << ltm->tm_mday << "-"
        << std::setw(2) << (ltm->tm_year % 100);
    return oss.str();
}

std::string getCurrentTime() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    int hour = ltm->tm_hour;
    char ampm = (hour >= 12) ? 'p' : 'a';
    if (hour > 12) hour -= 12;
    if (hour == 0) hour = 12;
    std::ostringstream oss;
    oss << std::setw(2) << hour << ":"
        << std::setfill('0') << std::setw(2) << ltm->tm_min << ampm;
    return oss.str();
}

std::string getFullPath(Directory* dir) {
    if (dir->parent == nullptr) return "C:\\";
    std::vector<std::string> parts;
    Directory* curr = dir;
    while (curr->parent != nullptr) {
        parts.push_back(curr->name);
        curr = curr->parent;
    }
    std::string path = "C:";
    for (int i = parts.size() - 1; i >= 0; --i) {
        path += "\\" + parts[i];
    }
    return path;
}

void printTree(Directory* dir, std::string prefix = "") {
    std::cout << prefix << dir->name << "\n";
    size_t count = 0;
    for (auto const& pair : dir->subdirs) {
        count++;
        bool isLast = (count == dir->subdirs.size());
        std::cout << prefix << (isLast ? "+---" : "|---") << pair.first << "\n";
        if (!pair.second->subdirs.empty()) {
            printTree(pair.second, prefix + (isLast ? "    " : "|   "));
        }
    }
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

int main() {
    Directory* root = new Directory("C:");
    Directory* dosDir = new Directory("DOS", root);
    Directory* gamesDir = new Directory("GAMES", root);
    root->subdirs["DOS"] = dosDir;
    root->subdirs["GAMES"] = gamesDir;

    root->files["COMMAND.COM"] = {"COMMAND.COM", "[Binary Executable Data]", "05-31-94", " 6:22a"};
    root->files["AUTOEXEC.BAT"] = {"AUTOEXEC.BAT", "@ECHO OFF\nPROMPT $P$G\nPATH C:\\DOS\nLH C:\\DOS\\SMARTDRV.EXE\n", "05-31-94", " 6:22a"};
    root->files["CONFIG.SYS"] = {"CONFIG.SYS", "DEVICE=C:\\DOS\\HIMEM.SYS\nDOS=HIGH,UMB\nFILES=30\nBUFFERS=20\n", "05-31-94", " 6:22a"};
    root->files["README.TXT"] = {"README.TXT", "Welcome to MS-DOS 6.22 C++ Recreation!\nType HELP to explore all available commands.\n", "05-31-94", " 6:22a"};

    dosDir->files["EDIT.COM"] = {"EDIT.COM", "[MS-DOS Editor Binary]", "05-31-94", " 6:22a"};
    dosDir->files["QBASIC.EXE"] = {"QBASIC.EXE", "[Microsoft QBasic 1.1]", "05-31-94", " 6:22a"};
    dosDir->files["MEM.EXE"] = {"MEM.EXE", "[Memory Diagnostic Tool]", "05-31-94", " 6:22a"};
    gamesDir->files["DOOM.TXT"] = {"DOOM.TXT", "IDKFA - Very Happy Ammo Added!\nIDDQD - Degreelessness Mode On!\n", "12-10-93", " 5:00p"};

    Directory* currentDir = root;
    std::string volumeLabel = "MS-DOS_622";
    std::string promptFormat = "$P$G";
    bool echoOn = true;

    std::map<std::string, std::string> envVars;
    envVars["COMSPEC"] = "C:\\COMMAND.COM";
    envVars["PATH"] = "C:\\DOS";
    envVars["PROMPT"] = "$P$G";
    envVars["TEMP"] = "C:\\DOS";

    std::cout << "Starting MS-DOS...\n\n";
    std::cout << "HIMEM is testing extended memory...done.\n";
    std::cout << "C:\\>LH C:\\DOS\\SMARTDRV.EXE\n\n";
    std::cout << "Microsoft(R) MS-DOS(R) Version 6.22\n";
    std::cout << "             (C)Copyright Microsoft Corp 1981-1994.\n\n";
    std::cout << "Type HELP for a list of available commands.\n\n";

    std::string input;

    while (true) {
        if (echoOn) {
            std::string displayPrompt = promptFormat;
            size_t pPos;
            while ((pPos = displayPrompt.find("$P")) != std::string::npos) {
                displayPrompt.replace(pPos, 2, getFullPath(currentDir));
            }
            while ((pPos = displayPrompt.find("$G")) != std::string::npos) {
                displayPrompt.replace(pPos, 2, ">");
            }
            while ((pPos = displayPrompt.find("$D")) != std::string::npos) {
                displayPrompt.replace(pPos, 2, getCurrentDate());
            }
            while ((pPos = displayPrompt.find("$T")) != std::string::npos) {
                displayPrompt.replace(pPos, 2, getCurrentTime());
            }
            std::cout << displayPrompt;
        }

        if (!std::getline(std::cin, input)) break;
        input = trim(input);
        if (input.empty()) continue;

        std::string cmd = input;
        std::string arg = "";
        size_t spacePos = input.find(' ');
        if (spacePos != std::string::npos) {
            cmd = input.substr(0, spacePos);
            arg = trim(input.substr(spacePos + 1));
        }

        if (toUpper(cmd) == "CD..") {
            cmd = "CD";
            arg = "..";
        } else if (toUpper(cmd) == "CD\\") {
            cmd = "CD";
            arg = "\\";
        }

        std::string upperCmd = toUpper(cmd);
        std::string upperArg = toUpper(arg);

        if (upperCmd == "EXIT") {
            std::cout << "Shutting down MS-DOS...\n";
            break;
        }
        else if (upperCmd == "HELP") {
            std::cout << "\nFor more information on a specific command, type HELP command-name\n";
            std::cout << "CD / CHDIR   Displays or changes the current directory.\n";
            std::cout << "CHKDSK       Checks a disk and displays a status report.\n";
            std::cout << "CLS          Clears the screen.\n";
            std::cout << "COLOR        Sets the console foreground and background colors (Windows).\n";
            std::cout << "COPY         Copies one file to another location.\n";
            std::cout << "DATE         Displays or sets the date.\n";
            std::cout << "DEL / ERASE  Deletes one or more files.\n";
            std::cout << "DIR          Displays a list of files and subdirectories.\n";
            std::cout << "ECHO         Displays messages, or turns command-echoing on or off.\n";
            std::cout << "EDIT         Starts MS-DOS Editor to create/edit text files.\n";
            std::cout << "EXIT         Quits the MS-DOS command interpreter.\n";
            std::cout << "FORMAT       Formats a disk for use with MS-DOS.\n";
            std::cout << "LABEL        Creates, changes, or deletes the volume label of a disk.\n";
            std::cout << "MD / MKDIR   Creates a directory.\n";
            std::cout << "MEM          Displays the amount of used and free memory.\n";
            std::cout << "PATH         Displays or sets a search path for executable files.\n";
            std::cout << "PAUSE        Suspends processing and displays a message.\n";
            std::cout << "PROMPT       Changes the MS-DOS command prompt.\n";
            std::cout << "QBASIC       Starts the Microsoft QBasic programming environment.\n";
            std::cout << "RD / RMDIR   Removes an empty directory.\n";
            std::cout << "REM          Records comments (remarks) in a batch file.\n";
            std::cout << "REN / RENAME Renames a file or files.\n";
            std::cout << "SET          Displays, sets, or removes MS-DOS environment variables.\n";
            std::cout << "TIME         Displays or sets the system time.\n";
            std::cout << "TREE         Graphically displays the directory structure.\n";
            std::cout << "TYPE         Displays the contents of a text file.\n";
            std::cout << "VER          Displays the MS-DOS version.\n";
            std::cout << "VOL          Displays the disk volume label and serial number.\n\n";
        }
        else if (upperCmd == "VER") {
            std::cout << "\nMS-DOS Version 6.22 (C++ Modern Recreation)\n\n";
        }
        else if (upperCmd == "CLS") {
            clearScreen();
        }
        else if (upperCmd == "DIR") {
            std::cout << "\n Volume in drive C is " << volumeLabel << "\n";
            std::cout << " Volume Serial Number is 1994-0622\n";
            std::cout << " Directory of " << getFullPath(currentDir) << "\n\n";

            if (currentDir->parent != nullptr) {
                std::cout << ".            <DIR>         05-31-94   6:22a\n";
                std::cout << "..           <DIR>         05-31-94   6:22a\n";
            }

            for (auto const& pair : currentDir->subdirs) {
                std::cout << std::left << std::setw(13) << pair.first
                          << "<DIR>         05-31-94   6:22a\n";
            }

            long totalBytes = 0;
            for (auto const& pair : currentDir->files) {
                const File& f = pair.second;
                std::string baseName = f.name;
                std::string ext = "";
                size_t dot = f.name.find('.');
                if (dot != std::string::npos) {
                    baseName = f.name.substr(0, dot);
                    ext = f.name.substr(dot + 1);
                }
                long fSize = f.content.size() * 12;
                totalBytes += fSize;

std::cout << std::left << std::setw(9) << baseName
<< std::setw(4) << ext
<< std::right << std::setw(10) << fSize << " "
<< f.date << "  " << f.time << "\n";
}
std::cout << std::right << std::setw(9) << currentDir->files.size() << " file(s)"
<< std::setw(15) << totalBytes << " bytes\n";
std::cout << std::right << std::setw(9) << currentDir->subdirs.size() << " dir(s)"
<< std::setw(15) << "524,288,000 bytes free\n\n";
}
else if (upperCmd == "CD" || upperCmd == "CHDIR") {
if (arg.empty()) {
std::cout << getFullPath(currentDir) << "\n\n";
} else if (arg == "\\") {
currentDir = root;
std::cout << "\n";
} else if (arg == "..") {
if (currentDir->parent != nullptr) {
currentDir = currentDir->parent;
}
std::cout << "\n";
} else if (currentDir->subdirs.count(upperArg)) {
currentDir = currentDir->subdirs[upperArg];
std::cout << "\n";
} else {
std::cout << "Invalid directory\n\n";
}
}
else if (upperCmd == "MD" || upperCmd == "MKDIR") {
if (upperArg.empty()) {
std::cout << "Required parameter missing\n\n";
} else if (currentDir->subdirs.count(upperArg) || currentDir->files.count(upperArg)) {
std::cout << "Directory already exists\n\n";
} else {
currentDir->subdirs[upperArg] = new Directory(upperArg, currentDir);
std::cout << "\n";
}
}
else if (upperCmd == "RD" || upperCmd == "RMDIR") {
if (upperArg.empty()) {
std::cout << "Required parameter missing\n\n";
} else if (!currentDir->subdirs.count(upperArg)) {
std::cout << "Invalid path, not directory,\nor directory not empty\n\n";
} else {
Directory* target = currentDir->subdirs[upperArg];
if (!target->subdirs.empty() || !target->files.empty()) {
std::cout << "Invalid path, not directory,\nor directory not empty\n\n";
} else {
delete target;
currentDir->subdirs.erase(upperArg);
std::cout << "\n";
}
}
}
else if (upperCmd == "TYPE") {
if (upperArg.empty()) {
std::cout << "Required parameter missing\n\n";
} else if (currentDir->files.count(upperArg)) {
std::cout << "\n" << currentDir->files[upperArg].content << "\n\n";
} else {
std::cout << "File not found - " << upperArg << "\n\n";
}
}
else if (upperCmd == "EDIT") {
if (upperArg.empty()) {
std::cout << "Specify a filename (e.g., EDIT NOTES.TXT)\n\n";
} else {
std::cout << "\n--- MS-DOS Editor (" << upperArg << ") ---\n";
std::cout << "Type your text below. Type ':SAVE' on a new line to save and exit.\n\n";
std::string line, fullText;
while (std::getline(std::cin, line)) {
if (toUpper(trim(line)) == ":SAVE") break;
fullText += line + "\n";
}
currentDir->files[upperArg] = {upperArg, fullText, getCurrentDate(), getCurrentTime()};
std::cout << "File saved.\n\n";
}
}
else if (upperCmd == "DEL" || upperCmd == "ERASE") {
if (upperArg.empty()) {
std::cout << "Required parameter missing\n\n";
} else if (currentDir->files.count(upperArg)) {
currentDir->files.erase(upperArg);
std::cout << "\n";
} else {
std::cout << "File not found\n\n";
}
}
else if (upperCmd == "REN" || upperCmd == "RENAME") {
size_t sp = upperArg.find(' ');
if (sp == std::string::npos) {
std::cout << "Required parameter missing\n\n";
} else {
std::string oldName = upperArg.substr(0, sp);
std::string newName = trim(upperArg.substr(sp + 1));
if (!currentDir->files.count(oldName)) {
std::cout << "File not found\n\n";
} else if (currentDir->files.count(newName)) {
std::cout << "Duplicate file name or file in use\n\n";
} else {
File f = currentDir->files[oldName];
f.name = newName;
currentDir->files.erase(oldName);
currentDir->files[newName] = f;
std::cout << "\n";
}
}
}
else if (upperCmd == "COPY") {
size_t sp = upperArg.find(' ');
if (sp == std::string::npos) {
std::cout << "Required parameter missing\n\n";
} else {
std::string src = upperArg.substr(0, sp);
std::string dst = trim(upperArg.substr(sp + 1));
if (!currentDir->files.count(src)) {
std::cout << "File not found - " << src << "\n\n";
} else {
File f = currentDir->files[src];
f.name = dst;
f.date = getCurrentDate();
f.time = getCurrentTime();
currentDir->files[dst] = f;
std::cout << "        1 file(s) copied.\n\n";
}
}
}
else if (upperCmd == "ECHO") {
if (arg.empty()) {
std::cout << "ECHO is " << (echoOn ? "on" : "off") << "\n\n";
} else if (upperArg == "ON") {
echoOn = true;
} else if (upperArg == "OFF") {
echoOn = false;
} else {
std::cout << arg << "\n\n";
}
}
else if (upperCmd == "DATE") {
std::cout << "Current date is " << getCurrentDate() << "\n\n";
}
else if (upperCmd == "TIME") {
std::cout << "Current time is " << getCurrentTime() << "\n\n";
}
else if (upperCmd == "MEM") {
std::cout << "\nMemory Type        Total  =   Used  +   Free\n";
std::cout << "----------------  -------   -------   -------\n";
std::cout << "Conventional         640K       48K      592K\n";
std::cout << "Upper                 96K       64K       32K\n";
std::cout << "Reserved             384K      384K        0K\n";
std::cout << "Extended (XMS)    15,264K    2,112K   13,152K\n";
std::cout << "----------------  -------   -------   -------\n";
std::cout << "Total memory      16,384K    2,608K   13,776K\n\n";
std::cout << "Largest executable program size       592K (606,208 bytes)\n";
std::cout << "MS-DOS is resident in the high memory area.\n\n";
}
else if (upperCmd == "CHKDSK") {
std::cout << "\nVolume " << volumeLabel << " created 05-31-1994 6:22a\n";
std::cout << "Volume Serial Number is 1994-0622\n\n";
std::cout << "  540,672,000 bytes total disk space\n";
std::cout << "   16,384,000 bytes in 12 user files\n";
std::cout << "  524,288,000 bytes available on disk\n\n";
std::cout << "        8,192 bytes in each allocation unit\n";
std::cout << "       66,000 total allocation units on disk\n";
std::cout << "       64,000 available allocation units on disk\n\n";
std::cout << "      655,360 total bytes memory\n";
std::cout << "      606,208 bytes free\n\n";
}
else if (upperCmd == "TREE") {
std::cout << "\nDirectory PATH listing for Volume " << volumeLabel << "\n";
std::cout << "Volume Serial Number is 1994-0622\n";
printTree(currentDir);
std::cout << "\n";
}
else if (upperCmd == "VOL") {
std::cout << "\n Volume in drive C is " << volumeLabel << "\n";
std::cout << " Volume Serial Number is 1994-0622\n\n";
}
else if (upperCmd == "LABEL") {
if (arg.empty()) {
std::cout << "Volume in drive C is " << volumeLabel << "\n";
std::cout << "Volume label (11 characters, ENTER for none)? ";
std::string newLbl;
std::getline(std::cin, newLbl);
if (!newLbl.empty()) volumeLabel = toUpper(newLbl.substr(0, 11));
std::cout << "\n";
} else {
volumeLabel = toUpper(arg.substr(0, 11));
std::cout << "\n";
}
}
else if (upperCmd == "PROMPT") {
promptFormat = arg.empty() ? "$P$G" : upperArg;
envVars["PROMPT"] = promptFormat;
std::cout << "\n";
}
else if (upperCmd == "PATH") {
if (arg.empty()) {
std::cout << "PATH=" << envVars["PATH"] << "\n\n";
} else {
envVars["PATH"] = upperArg;
std::cout << "\n";
}
}
else if (upperCmd == "SET") {
if (arg.empty()) {
for (auto const& pair : envVars) {
std::cout << pair.first << "=" << pair.second << "\n";
}
std::cout << "\n";
} else {
size_t eq = arg.find('=');
if (eq != std::string::npos) {
std::string k = toUpper(trim(arg.substr(0, eq)));
std::string v = trim(arg.substr(eq + 1));
if (v.empty()) envVars.erase(k);
else envVars[k] = v;
}
std::cout << "\n";
}
}
else if (upperCmd == "PAUSE") {
std::cout << "Press any key to continue . . .\n";
std::cin.get();
std::cout << "\n";
}
else if (upperCmd == "REM") {
// Comment command
}
else if (upperCmd == "COLOR") {
#ifdef _WIN32
if (arg.empty()) {
system("color 07");
} else {
std::string cCmd = "color " + arg;
system(cCmd.c_str());
}
#else
std::cout << "COLOR is supported on Windows consoles.\n";
#endif
std::cout << "\n";
}
else if (upperCmd == "QBASIC") {
std::cout << "\n========================================\n";
std::cout << "   Microsoft(R) QBasic Version 1.1\n";
std::cout << "   (C) Copyright Microsoft Corp. 1991\n";
std::cout << "========================================\n";
std::cout << "QBasic interpreter loaded. Returning to DOS...\n\n";
}
else if (upperCmd == "FORMAT") {
if (upperArg == "C:") {
std::cout << "\nWARNING, ALL DATA ON NON-REMOVABLE DISK\n";
std::cout << "DRIVE C: WILL BE LOST!\n";
std::cout << "Proceed with Format (Y/N)? ";
std::string ans;
std::getline(std::cin, ans);
if (toUpper(trim(ans)) == "Y") {
std::cout << "\nJust kidding! This is a C++ simulation—your PC is completely safe :)\n\n";
} else {
std::cout << "\nFormat terminated.\n\n";
}
} else {
std::cout << "Required parameter missing (e.g., FORMAT C:)\n\n";
}
}
else {
std::cout << "Bad command or file name\n\n";
}
}
return 0;
}
