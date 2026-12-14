#include <cstdlib>  // getenv, system, atoi
#include <filesystem>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>  // chdir
#include <vector>
using namespace std;

vector<string> splitString(string str, string delimiter) {
  vector<string> result;
  size_t pos = 0;
  while ((pos = str.find(delimiter)) != string::npos) {
    result.push_back(str.substr(0, pos));
    str.erase(0, pos + delimiter.length());
  }
  result.push_back(str);
  return result;
}

// Look through every folder in PATH for an executable file called `arg`.
// Returns its full path, or "" if there is none.
string findExecutable(string path, string arg) {
  for (string dirPath : splitString(path, ":")) {
    struct stat sb;
    try {
      auto check = filesystem::directory_iterator(dirPath);
    } catch (const filesystem::filesystem_error &e) {
      continue;  // not a readable folder: skip it
    }
    for (const auto &entry : filesystem::directory_iterator(dirPath)) {
      string candidate = entry.path().string();
      // a regular file (not a folder) that the user may execute
      if (stat(candidate.c_str(), &sb) == 0 && !(sb.st_mode & S_IFDIR) && (sb.st_mode & S_IXUSR) != 0) {
        if (entry.path().filename().string() == arg)
          return dirPath + "/" + arg;
      }
    }
  }
  return "";
}

bool isBuiltin(const string &name) {
  return name == "echo" || name == "exit" || name == "type" || name == "pwd" || name == "cd";
}

int main() {
  // Flush after every cout / cerr
  cout << unitbuf;
  cerr << unitbuf;

  const char *pathEnv = getenv("PATH");
  string path = pathEnv ? pathEnv : "";

  while (true) {
    cout << "$ ";
    string input;
    if (!getline(cin, input)) {  // Ctrl-D / end of input
      cout << endl;
      return 0;
    }
    if (input.empty()) continue;
    vector<string> args(splitString(input, " "));

    if (args[0] == "exit") {
      return args.size() > 1 ? atoi(args[1].c_str()) : 0;
    } else if (args[0] == "echo") {
      cout << (input.size() > 5 ? input.substr(5) : "") << endl;
    } else if (args[0] == "type") {
      if (args.size() < 2) continue;
      if (isBuiltin(args[1])) {
        cout << args[1] << " is a shell builtin" << endl;
      } else if (string found = findExecutable(path, args[1]); found != "") {
        cout << args[1] << " is " << found << endl;
      } else {
        cout << args[1] << ": not found" << endl;
      }
    } else if (args[0] == "pwd") {
      cout << filesystem::current_path().string() << endl;
    } else if (args[0] == "cd") {
      // cd must change THIS process's folder, so it can't be run through system()
      string target = args.size() > 1 ? args[1] : "~";
      if (target == "~" || target.rfind("~/", 0) == 0) {
        const char *home = getenv("HOME");
        target = string(home ? home : "") + target.substr(1);
      }
      if (chdir(target.c_str()) != 0) {
        cout << "cd: " << args[1] << ": No such file or directory" << endl;
      }
    } else if (findExecutable(path, args[0]) != "") {
      int status = system(input.c_str());
      (void)status;
    } else {
      cout << input << ": command not found" << endl;
    }
  }
}
