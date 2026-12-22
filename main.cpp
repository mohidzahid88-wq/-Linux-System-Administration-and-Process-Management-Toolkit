#include <iostream>
#include <limits>
#include <cstdlib>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
using namespace std;

// Function declarations
void systemInformation();
void processMonitoring();
void fileDirectoryManagement();
void processCreation();
void processExecution();
void processSynchronization();
void filePermissions();
void advancedFeatures();

// Input validation function
int getChoice()
{
    int choice;

    while (true)
    {
        cout << "Enter your choice: ";

        if (cin >> choice)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }

        cout << "Invalid input! Please enter a number.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Main program
int main()
{
    int choice;

    while (true)
    {
        cout << "\n========================================\n";
        cout << "     LINUX SYSTEM ADMINISTRATION TOOLKIT\n";
        cout << "========================================\n";

        cout << "1. System Information\n";
        cout << "2. Process Monitoring\n";
        cout << "3. File and Directory Management\n";
        cout << "4. Process Creation (fork)\n";
        cout << "5. Process Execution (exec)\n";
        cout << "6. Process Termination and Synchronization\n";
        cout << "7. File Permissions Management\n";
        cout << "8. Advanced Features\n";
        cout << "9. Exit\n";

        choice = getChoice();

        switch (choice)
        {
            case 1:
                systemInformation();
                break;

            case 2:
                processMonitoring();
                break;

            case 3:
                fileDirectoryManagement();
                break;

            case 4:
                processCreation();
                break;

            case 5:
                processExecution();
                break;

            case 6:
                processSynchronization();
                break;

            case 7:
                filePermissions();
                break;

            case 8:
                advancedFeatures();
                break;

            case 9:
                cout << "\nExiting program...\n";
                return 0;

            default:
                cout << "\nInvalid choice! Please select 1-9.\n";
        }
    }

    return 0;
}

// Module 1: System Information
void systemInformation()
{
    cout << "\n-------- SYSTEM INFORMATION --------\n\n";

    cout << "Username: " << flush;
    system("whoami");

    cout << "Operating System: " << flush;
    system("uname -s");

    cout << "Current Date and Time: " << flush;
    system("date");

    cout << "\nCPU Information:\n";
    system("lscpu | grep 'Model name' | head -1");

    cout << "\nMemory Usage:\n";
    system("free -h");

    cout << "\nDisk Usage:\n";
    system("df -h /");
cout << "\nSystem Uptime: " << flush;
    system("uptime -p");

    cout << "\nSystem information displayed successfully!\n";
}
// Temporary functions for remaining modules
// These will be replaced with their complete implementations.
// Module 2: Process Monitoring and Management
void processMonitoring()
{
    int choice;

    while (true)
    {
        cout << "\n-------- PROCESS MONITORING --------\n";
        cout << "1. Display Running Processes\n";
        cout << "2. Search for a Process\n";
        cout << "3. Terminate a Process\n";
        cout << "4. Return to Main Menu\n";

        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1)
        {
            cout << "\n-------- RUNNING PROCESSES --------\n";
            system("ps -eo pid,comm,state --sort=pid");
        }
        else if (choice == 2)
        {
            string processName;

            cout << "Enter process name: ";
            getline(cin, processName);

            if (processName.empty())
            {
                cout << "Process name cannot be empty.\n";
                continue;
            }

            cout << "\nSearching for process: " << processName << "\n";

            string command = "pgrep -a '" + processName + "'";

            int result = system(command.c_str());

            if (result != 0)
            {
                cout << "Process not found.\n";
            }
            else
            {
                cout << "Process search completed successfully.\n";
            }
        }
        else if (choice == 3)
        {
            int pid;

            cout << "Enter PID to terminate: ";

            if (!(cin >> pid))
            {
                cout << "Invalid PID. Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (pid <= 0)
            {
                cout << "Invalid PID.\n";
                continue;
            }

            string command = "kill " + to_string(pid);

            int result = system(command.c_str());

            if (result == 0)
            {
                cout << "Process " << pid << " terminated successfully.\n";
            }
            else
            {
                cout << "Process does not exist or cannot be terminated.\n";
            }
        }
        else if (choice == 4)
        {
            cout << "Returning to Main Menu...\n";
            break;
        }
        else
        {
            cout << "Invalid choice! Please select 1-4.\n";
        }
    }
}

// Module 3: File and Directory Management
void fileDirectoryManagement()
{
    int choice;

    while (true)
    {
        cout << "\n-------- FILE AND DIRECTORY MANAGEMENT --------\n";
        cout << "1. Create File\n";
        cout << "2. Create Directory\n";
        cout << "3. List Directory Contents\n";
        cout << "4. Copy File\n";
        cout << "5. Rename/Move File\n";
        cout << "6. Delete File\n";
        cout << "7. Display File Information\n";
        cout << "8. Return to Main Menu\n";

        cout << "Enter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Option 1: Create File
        if (choice == 1)
        {
            string filename;

            cout << "Enter file name: ";
            getline(cin, filename);

            if (filename.empty())
            {
                cout << "Error: File name cannot be empty.\n";
                continue;
            }

            string command = "touch \"" + filename + "\"";
            int result = system(command.c_str());

            if (result == 0)
            {
                cout << "File created successfully!\n";
            }
            else
            {
                cout << "Error: Could not create file.\n";
            }
        }

        // Option 2: Create Directory
        else if (choice == 2)
        {
            string dirname;

            cout << "Enter directory name: ";
            getline(cin, dirname);

            if (dirname.empty())
            {
                cout << "Error: Directory name cannot be empty.\n";
                continue;
            }

            string command = "mkdir \"" + dirname + "\"";
            int result = system(command.c_str());

            if (result == 0)
            {
                cout << "Directory created successfully!\n";
            }
            else
            {
                cout << "Error: Directory may already exist.\n";
            }
        }

        // Option 3: List Directory Contents
        else if (choice == 3)
        {
            cout << "\n-------- DIRECTORY CONTENTS --------\n";
            system("ls -lah");
        }

        // Option 4: Copy File
        else if (choice == 4)
        {
            string source;
            string destination;

            cout << "Enter source file: ";
            getline(cin, source);

            cout << "Enter destination file: ";
            getline(cin, destination);

            if (source.empty() || destination.empty())
            {
                cout << "Error: File names cannot be empty.\n";
                continue;
            }

            string command = "cp \"" + source + "\" \"" + destination + "\"";
            int result = system(command.c_str());

            if (result == 0)
            {
                cout << "File copied successfully!\n";
            }
            else
            {
                cout << "Error: Source file may not exist or copy failed.\n";
            }
        }

        // Option 5: Rename or Move
        else if (choice == 5)
        {
            string oldName;
            string newName;

            cout << "Enter current file/directory name: ";
            getline(cin, oldName);

            cout << "Enter new name/location: ";
            getline(cin, newName);

            if (oldName.empty() || newName.empty())
            {
                cout << "Error: Names cannot be empty.\n";
                continue;
            }

            string command = "mv \"" + oldName + "\" \"" + newName + "\"";
            int result = system(command.c_str());

            if (result == 0)
            {
                cout << "File/directory renamed or moved successfully!\n";
            }
            else
            {
                cout << "Error: Source may not exist or operation failed.\n";
            }
        }

        // Option 6: Delete File
        else if (choice == 6)
        {
            string filename;

            cout << "Enter file name to delete: ";
            getline(cin, filename);

            if (filename.empty())
            {
                cout << "Error: File name cannot be empty.\n";
                continue;
            }

            string command = "rm \"" + filename + "\"";
            int result = system(command.c_str());

            if (result == 0)
            {
                cout << "File deleted successfully!\n";
            }
            else
            {
                cout << "Error: File does not exist or could not be deleted.\n";
            }
        }

        // Option 7: Display File Information
        else if (choice == 7)
        {
            string filename;

            cout << "Enter file name: ";
            getline(cin, filename);

            if (filename.empty())
            {
                cout << "Error: File name cannot be empty.\n";
                continue;
            }

            string command = "stat \"" + filename + "\"";
            int result = system(command.c_str());

            if (result != 0)
            {
                cout << "Error: File does not exist or information cannot be displayed.\n";
            }
        }

        // Option 8: Return to Main Menu
        else if (choice == 8)
        {
            cout << "Returning to Main Menu...\n";
            break;
        }

        else
        {
            cout << "Invalid choice! Please select 1-8.\n";
        }
    }
}
void processCreation()
{
    cout << "\n-------- PROCESS CREATION (FORK) --------\n";

    pid_t child1 = fork();

    if (child1 < 0)
    {
        cout << "Error: First child process could not be created.\n";
        return;
    }

    if (child1 == 0)
    {
        cout << "\nChild 1 created successfully.\n";
        cout << "Child 1 PID: " << getpid() << "\n";
        cout << "Child 1 Parent PID: " << getppid() << "\n";

        cout << "Child 1 is performing its task...\n";

        cout << "Child 1 completed successfully.\n";
        exit(0);
    }

    // Parent creates second child
    pid_t child2 = fork();

    if (child2 < 0)
    {
        cout << "Error: Second child process could not be created.\n";
        waitpid(child1, nullptr, 0);
        return;
    }

    if (child2 == 0)
    {
        cout << "\nChild 2 created successfully.\n";
        cout << "Child 2 PID: " << getpid() << "\n";
        cout << "Child 2 Parent PID: " << getppid() << "\n";

        cout << "Child 2 is performing its task...\n";

        cout << "Child 2 completed successfully.\n";
        exit(0);
    }

    // Parent process
    cout << "\nParent process is running.\n";
    cout << "Parent PID: " << getpid() << "\n";
    cout << "Child 1 PID: " << child1 << "\n";
    cout << "Child 2 PID: " << child2 << "\n";

    waitpid(child1, nullptr, 0);
    waitpid(child2, nullptr, 0);

    cout << "\nBoth child processes have completed.\n";
    cout << "Process creation module completed successfully.\n";
}

void processExecution()
{
    cout << "\n-------- PROCESS EXECUTION (EXEC) --------\n";

    pid_t child = fork();

    if (child < 0)
    {
        cout << "Error: fork() failed. Child process could not be created.\n";
        return;
    }

    if (child == 0)
    {
        cout << "Before exec(): executing the Linux program 'ls'...\n";

        // Direct exec system call
        execl("/bin/ls", "ls", "-l", nullptr);

        // This statement executes ONLY if exec() fails
        cout << "Error: exec() failed. Could not execute /bin/ls.\n";
        exit(1);
    }
    else
    {
        int status;

        // Parent waits for the child process
        waitpid(child, &status, 0);

        if (WIFEXITED(status))
        {
            cout << "\nChild process finished.\n";
            cout << "Child exit status: "
                 << WEXITSTATUS(status) << "\n";
        }

        cout << "Process execution completed successfully.\n";
    }

}
void processSynchronization()
{
    cout << "\n-------- PROCESS TERMINATION AND SYNCHRONIZATION --------\n";

    // Normal child process with exit(0)
    pid_t child1 = fork();

    if (child1 < 0)
    {
        cout << "Error: fork() failed for child 1.\n";
        return;
    }

    if (child1 == 0)
    {
        cout << "\nChild 1 is running.\n";
        cout << "Child 1 PID: " << getpid() << "\n";
        cout << "Child 1 will exit with status 0.\n";

        exit(0);
    }

    // Parent waits for Child 1
    int status1;

    waitpid(child1, &status1, 0);

    if (WIFEXITED(status1))
    {
        cout << "\nParent waited for Child 1.\n";
        cout << "Child 1 exit status: "
             << WEXITSTATUS(status1) << "\n";
    }

    // Child process with exit(1)
    pid_t child2 = fork();

    if (child2 < 0)
    {
        cout << "Error: fork() failed for child 2.\n";
        return;
    }

    if (child2 == 0)
    {
        cout << "\nChild 2 is running.\n";
        cout << "Child 2 PID: " << getpid() << "\n";
        cout << "Child 2 will exit with status 1.\n";

        exit(1);
    }

    // Parent waits for Child 2
    int status2;

    waitpid(child2, &status2, 0);

    if (WIFEXITED(status2))
    {
        cout << "\nParent waited for Child 2.\n";
        cout << "Child 2 exit status: "
             << WEXITSTATUS(status2) << "\n";
    }

    // Zombie process demonstration
    cout << "\n-------- ZOMBIE PROCESS DEMONSTRATION --------\n";

    pid_t zombie = fork();

    if (zombie < 0)
    {
        cout << "Error: fork() failed for zombie demonstration.\n";
        return;
    }

    if (zombie == 0)
    {
        cout << "Zombie child is exiting immediately.\n";
        exit(0);
    }

    cout << "Zombie child PID: " << zombie << "\n";
    cout << "Parent has not collected the child yet.\n";

    sleep(2);

    cout << "Parent is now collecting the zombie child.\n";

    waitpid(zombie, nullptr, 0);

    cout << "Zombie process has been cleaned up successfully.\n";

    // Orphan process demonstration
    cout << "\n-------- ORPHAN PROCESS DEMONSTRATION --------\n";

    pid_t orphanParent = fork();

    if (orphanParent < 0)
    {
        cout << "Error: fork() failed for orphan demonstration.\n";
        return;
    }

    if (orphanParent == 0)
    {
        // Create a grandchild
        pid_t orphanChild = fork();

        if (orphanChild < 0)
        {
            cout << "Error: second fork() failed.\n";
            exit(1);
        }

        if (orphanChild == 0)
        {
            cout << "Orphan process created.\n";
            cout << "Orphan PID: " << getpid() << "\n";
            cout << "Original Parent PID: " << getppid() << "\n";

            sleep(2);

            cout << "Orphan process is still running after its parent exited.\n";
            cout << "Current Parent PID: " << getppid() << "\n";

            exit(0);
        }

        cout << "Intermediate parent process is exiting.\n";
        exit(0);
    }

    // Main parent waits for intermediate parent
    waitpid(orphanParent, nullptr, 0);

    cout << "\nOrphan process demonstration completed.\n";

    cout << "\n-------- ORPHAN VS ZOMBIE --------\n";
    cout << "Orphan: A child process whose parent has terminated.\n";
    cout << "Zombie: A child process that has terminated but whose parent\n";
    cout << "        has not yet collected its exit status.\n";

    cout << "\nProcess termination and synchronization completed successfully.\n";
}

void filePermissions()
{
    cout << "\n-------- FILE PERMISSIONS MANAGEMENT --------\n";

    string filename;

    cout << "Enter file name: ";
    getline(cin, filename);

    if (filename.empty())
    {
        cout << "File name cannot be empty.\n";
        return;
    }

    // Check whether the file exists
    string checkCommand = "test -e \"" + filename + "\"";

    if (system(checkCommand.c_str()) != 0)
    {
        cout << "Error: File does not exist.\n";
        return;
    }

    // Display current permissions
    cout << "\nCurrent permissions:\n";

    string statCommand = "ls -l \"" + filename + "\"";

    if (system(statCommand.c_str()) != 0)
    {
        cout << "Error: Could not display file permissions.\n";
        return;
    }

    cout << "\nPermission meanings:\n";
    cout << "r = Read\n";
    cout << "w = Write\n";
    cout << "x = Execute\n";

    cout << "\nChoose Permission Setting:\n";
    cout << "A. 755 - Owner: Read, Write, Execute\n";
    cout << "B. 644 - Owner: Read, Write; Others: Read\n";
    cout << "C. 700 - Owner: Read, Write, Execute; Others: No Permission\n";
    cout << "D. Return to Main Menu\n";

    char choice;

    cout << "Enter choice: ";

    if (!(cin >> choice))
    {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string permission;

    if (choice == 'A' || choice == 'a')
    {
        permission = "755";
    }
    else if (choice == 'B' || choice == 'b')
    {
        permission = "644";
    }
    else if (choice == 'C' || choice == 'c')
    {
        permission = "700";
    }
    else if (choice == 'D' || choice == 'd')
    {
        cout << "Returning to Main Menu...\n";
        return;
    }
    else
    {
        cout << "Invalid choice! Please select A, B, C, or D.\n";
        return;
    }

    // Change file permissions
    string chmodCommand = "chmod " + permission + " \"" + filename + "\"";

    int result = system(chmodCommand.c_str());

    if (result != 0)
    {
        cout << "Error: Permission change failed.\n";
        return;
    }

    cout << "\nPermissions changed successfully to " << permission << ".\n";

    // Display updated permissions
    cout << "Updated permissions:\n";

    if (system(statCommand.c_str()) != 0)
    {
        cout << "Error: Could not display updated permissions.\n";
        return;
    }

    cout << "\nFile permissions management completed successfully.\n";
}

void advancedFeatures()
{
    cout << "\n-------- ADVANCED FEATURES --------\n";

cout << "A. System Health Report\n";
cout << "B. Automatic Backup\n";
cout << "C. Integration Challenge\n";
cout << "D. Return to Main Menu\n";
    char choice;

    cout << "\nEnter choice: ";

    if (!(cin >> choice))
    {
        cout << "Invalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choice == 'A' || choice == 'a')
    {
        cout << "\n-------- SYSTEM HEALTH REPORT --------\n";

        cout << "\nCPU Information:\n";
        system("lscpu | grep 'Model name' | head -1");

        cout << "\nMemory Usage:\n";
        system("free -h");

        cout << "\nDisk Usage:\n";
        system("df -h /");

        cout << "\nSystem Uptime:\n";
        system("uptime -p");

        cout << "\nSystem health report generated successfully.\n";
    }
    else if (choice == 'B' || choice == 'b')
    {
        string filename;

        cout << "\nEnter file to backup: ";
        getline(cin, filename);

        if (filename.empty())
        {
            cout << "File name cannot be empty.\n";
            return;
        }

        string backupName = filename + ".backup";

        string command = "cp \"" + filename + "\" \"" + backupName + "\"";

        int result = system(command.c_str());

        if (result == 0)
        {
            cout << "\nBackup created successfully.\n";
            cout << "Backup file: " << backupName << "\n";
        }
        else
        {
            cout << "Error: Backup could not be created.\n";
        }
    }
else if (choice == 'D' || choice == 'd')    {
        cout << "Returning to Main Menu...\n";
    }
else if (choice == 'C' || choice == 'c')
{
    cout << "\n-------- INTEGRATION CHALLENGE --------\n";
    cout << "\nStudentRecords created\n";
    cout << "        ↓\n";
    cout << "student.txt created\n";
    cout << "        ↓\n";
    cout << "Permission 644\n";
    cout << "        ↓\n";
    cout << "fork()\n";
    cout << "        ↓\n";
    cout << "child\n";
    cout << "        ↓\n";
    cout << "exec()\n";
    cout << "        ↓\n";
    cout << "parent waits\n";
    cout << "        ↓\n";
    cout << "exit status\n";
    cout << "        ↓\n";
    cout << "final process status\n";
    cout << "        ↓\n";
    cout << "backup\n";
    cout << "\n";

    // Create StudentRecords directory
    int result = system("mkdir -p StudentRecords");

    if (result != 0)
    {
        cout << "Error: Could not create StudentRecords directory.\n";
        return;
    }

    cout << "StudentRecords directory created successfully.\n";

    // Create student.txt
    result = system("touch StudentRecords/student.txt");

    if (result != 0)
    {
        cout << "Error: Could not create student.txt.\n";
        return;
    }

    cout << "student.txt created successfully.\n";

    // Set permission to 644
    result = system("chmod 644 StudentRecords/student.txt");

    if (result != 0)
    {
        cout << "Error: Could not set permission to 644.\n";
        return;
    }

    cout << "Permission 644 applied successfully.\n";

    // Create child process
    pid_t child = fork();

    if (child < 0)
    {
        cout << "Error: fork() failed.\n";
        return;
    }

    if (child == 0)
    {
        cout << "\nChild process created.\n";
        cout << "Child PID: " << getpid() << "\n";

        cout << "Child is executing ls using exec().\n";

        execl("/bin/ls", "ls", "-l", "StudentRecords", nullptr);

        cout << "Error: exec() failed.\n";
        exit(1);
    }

    // Parent process
    cout << "\nParent is waiting for child...\n";

    int status;

    waitpid(child, &status, 0);

    if (WIFEXITED(status))
    {
        cout << "\nChild completed successfully.\n";
        cout << "Child exit status: "
             << WEXITSTATUS(status) << "\n";
    }

    // Final process status
    cout << "\nFinal Process Status:\n";
    cout << "Child PID: " << child << "\n";
    cout << "Child process has finished.\n";

    // Backup student.txt
    result = system(
        "cp StudentRecords/student.txt StudentRecords/student.txt.backup"
    );

    if (result != 0)
    {
        cout << "Error: Backup could not be created.\n";
        return;
    }

    cout << "Backup created successfully.\n";
    cout << "Backup file: StudentRecords/student.txt.backup\n";

    cout << "\nIntegration Challenge completed successfully.\n";
}
    else
    {
        cout << "Invalid choice! Please select A, B, or C.\n";
    }
}
