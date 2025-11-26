#include <iostream>
#include <cstring>
#include <cstdlib>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <chrono>
#include <ctime>
#include <thread> 
#include <vector>

// ---------------------------------------------------------------------------
// NOTE:
// This code is a simplified educational example of a socket-based "app"
// for an insulin pump–style system. It MUST NOT be used in any real medical
// context. It was written for learning purposes only.
// ---------------------------------------------------------------------------
using namespace std;

class Database
{
public:
    string name;
    double basalRate; // Basal insulin rate in units per hour
    double insulinToCarbRatio; // Insulin-to-carbohydrate ratio (units per gram)

    double lowGlucoseAlert; // Default low glucose alert threshold (mg/dL)
    double highGlucoseAlert; // Default high glucose alert threshold (mg/dL)
    bool sensorFailureAlert = true;
    double glucoseLevel;
    
};

class Communication
{
public:

    bool insulinPumpConnected = false;
    bool cgmConnected = false;
    bool controllerConnected = false;

    void displayConnectionStatus()
    {
        cout << "Connection Status:" <<endl;
        cout << "Insulin Pump: " << (insulinPumpConnected ? "Connected" : "Disconnected")<<endl;
        cout << "CGM: " << (cgmConnected ? "Connected" : "Disconnected") <<endl;
        cout << "Controller: " << (controllerConnected ? "Connected" : "Disconnected")<<endl;
        this_thread::sleep_for(chrono::seconds(1));
    }
};

class User_Interface{
    public:

    void select_(){
        
        cout<<endl;
        cout<<"1-Time"<<endl;
        cout<<"2-Check Levels"<<endl;
        cout<<"3-Input Number Of Carbohydrates And Calculate Bolus"<<endl; //users can input number of carbs that they are consuming and and system must calculate the appropriate insulin bolus
        cout<<"4-Adjust Basal Rate"<<endl; //Users should have the ability to adjust their basal insulin rates based on factors like time of day, activity level, or illness.
        cout<<"5-Alarms"<<endl; //Users should be able to set and customize alerts for low or high blood glucose levels, sensor failures, and other system-related issues.
        cout<<"6-Settings And Profiles"<<endl; //Users should be able to create and save different profiles with specific settings for various situations, such as normal daily routine, exercise, and sick days.
        cout<<"7-Connection Status"<<endl; //Indicators showing the status of connections between components, such as the insulin pump, CGM, and the controller.
        cout<<"8-Support and Help"<<endl;
        cout<<"9-Exit"<<endl;
        cout<<endl;
    }
};

const int PORT = 8080;
const char* device_IP = "0.0.0.0";

int main() {
    int userSocket;
    struct sockaddr_in deviceAddr;
    User_Interface obj;

    userSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (userSocket == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    memset(&deviceAddr, 0, sizeof(deviceAddr));
    deviceAddr.sin_family = AF_INET;
    deviceAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, device_IP, &(deviceAddr.sin_addr));

    if (connect(userSocket, (struct sockaddr *)&deviceAddr, sizeof(deviceAddr)) == -1) {
        perror("Error connecting to device");
        close(userSocket);
        exit(EXIT_FAILURE);
    }

    char buffer[1024];

        cout<<"-----------------------------------"<<endl;
        cout<<"| Wake the App | Turn off the App |"<<endl;
        cout<<"-----------------------------------"<<endl;

        std::cout << "Type 'wake' to wake the device up or type 'off' to quit): ";
        std::cin.getline(buffer, sizeof(buffer));
        send(userSocket, buffer, strlen(buffer), 0);

         if (strcmp(buffer, "wake") == 0){
            int selection;
            
            for(int i ; selection!=9 ; i++){
            obj.select_();
            cout<<"Please select:"<<endl;
            cin>>selection;

            if(send(userSocket, &selection, sizeof(selection), 0)== -1) {
                perror("Error sending data to device");
                close(userSocket);
                exit(EXIT_FAILURE);
            }
            cout<<"You have selected "<<selection<<endl;

            if(selection==1){
                auto now = chrono::system_clock::now();
                       time_t currentTime = chrono::system_clock::to_time_t(now);
                       cout<<ctime(&currentTime) <<flush;
                       this_thread::sleep_for(chrono::seconds(1));
            }

            if(selection==2){
                cout<<"Please select from these subselections:"<<endl;
                cout<<endl;
                       
                char subSelection[1024];
                       
                cout<<"a-Check the blood sugar level"<<endl; 
                cout<<"b-Check the battery level"<<endl;
                cout<<"c-Check insulin reservoir level"<<endl;
                cout<<"Press anything else to exit."<<endl;
                    
                cin>>subSelection;
                
                send(userSocket, subSelection, strlen(subSelection), 0);
            
                if(subSelection[0]=='a'){
                   int sugarLevel;
                   if (recv(userSocket, &sugarLevel, sizeof(sugarLevel), 0) == -1){
                       perror("Error receiving data from device");
                       close(userSocket);
                       exit(EXIT_FAILURE);
                    }
                    cout<<sugarLevel<<" mmol/L"<<endl;
                }

                if(subSelection[0]=='b'){
                   int batteryLevel;
                   if (recv(userSocket, &batteryLevel, sizeof(batteryLevel), 0) == -1){
                       perror("Error receiving data from device");
                       close(userSocket);
                       exit(EXIT_FAILURE);
                    }
                    cout<<"%"<<batteryLevel<<endl;
                }

                if(subSelection[0]=='c'){
                   int reservoirLevel;
                   if (recv(userSocket, &reservoirLevel, sizeof(reservoirLevel), 0) == -1){
                       perror("Error receiving data from device");
                       close(userSocket);
                       exit(EXIT_FAILURE);
                    }
                    cout<<"%"<<reservoirLevel<<endl;
                    
                }
            }

            if(selection==3){
                double carbs;
                cout << "Enter the amount of carbs in grams: ";
                cin >> carbs;

                if (send(userSocket, &carbs, sizeof(carbs), 0) == -1) {
                    perror("Error sending data to device");
                    close(userSocket);
                    exit(EXIT_FAILURE);
                }

                double bolus;
                if (recv(userSocket, &bolus, sizeof(bolus), 0) == -1) {
                    perror("Error receiving data from device");
                    close(userSocket);
                    exit(EXIT_FAILURE);
                }

                cout << "The calculated bolus is: " << bolus <<endl;
            }

            if(selection==4){
                      Database objd;
                      
                if(recv(userSocket, &objd.basalRate, sizeof(objd.basalRate), 0)==-1){
                   perror("Error receiving data from device");
                   close(userSocket);
                   exit(EXIT_FAILURE);
                }

                cout << "Current Basal Rate: " << objd.basalRate << " units/hour"<<endl;
                cout << "Enter the new basal rate (units/hour): ";
                cin >> objd.basalRate;

                if(send(userSocket, &objd.basalRate, sizeof(objd.basalRate), 0) == -1){
                   perror("Error sending data to device");
                   close(userSocket);
                   exit(EXIT_FAILURE);
                }
                       
                            
                cout << "Updated Basal Rate: " << objd.basalRate << " units/hour"<<endl;
            }

            if(selection==5){

                Database objd;
                bool running=true;

                if(recv(userSocket, &objd.lowGlucoseAlert, sizeof(objd.lowGlucoseAlert), 0)==-1){
                    perror("Error receiving data from device");
                    close(userSocket);
                    exit(EXIT_FAILURE);
                }
            
                if(recv(userSocket, &objd.highGlucoseAlert, sizeof(objd.highGlucoseAlert), 0)==-1){
                    perror("Error receiving data from device");
                    close(userSocket);
                    exit(EXIT_FAILURE);
                }

            

                    int oneOrTwo;

                    cout << "1-Enter The Blood Glucose Level"<<endl;
                    cout << "2-Alarm Settings:" <<endl;
                    cin>>oneOrTwo;

                    if(send(userSocket, &oneOrTwo, sizeof(oneOrTwo), 0) == -1){
                       perror("Error sending data to device");
                       close(userSocket);
                       exit(EXIT_FAILURE);
                    }

                    if (oneOrTwo == 1) {
                        cout << "Please enter the blood glucose level: ";
                        cin >> objd.glucoseLevel;

                        if (send(userSocket, &objd.glucoseLevel, sizeof(objd.glucoseLevel), 0) == -1) {
                            perror("Error sending data to device");
                            close(userSocket);
                            exit(EXIT_FAILURE);
                        }

                        char buffer[1024];
                        int bytesRead = recv(userSocket, buffer, sizeof(buffer), 0);
                        if (bytesRead == -1) {
                            perror("Receiving message failed");
                        } 
                        else if (bytesRead == 0) {
                            running = false;
                        } 
                        else {
                            buffer[bytesRead] = '\0'; 
                            cout<< buffer <<endl;
                        }
                    } 
                    else if (oneOrTwo == 2) {
                        cout << "Low Glucose Alert: " << objd.lowGlucoseAlert << " mg/dL" << endl;
                        cout << "High Glucose Alert: " << objd.highGlucoseAlert << " mg/dL" << endl;
                        cout << "Sensor Failure Alert: " << (objd.sensorFailureAlert ? "Enabled" : "Disabled") << endl;

                        cout << "Enter the new low glucose alert threshold (mg/dL): ";
                        cin >> objd.lowGlucoseAlert;
                        if (send(userSocket, &objd.lowGlucoseAlert, sizeof(objd.lowGlucoseAlert), 0) == -1) {
                            perror("Error sending data to device");
                            close(userSocket);
                            exit(EXIT_FAILURE);
                        }

                        cout << "Enter the new high glucose alert threshold (mg/dL): ";
                        cin >> objd.highGlucoseAlert;
                        if (send(userSocket, &objd.highGlucoseAlert, sizeof(objd.highGlucoseAlert), 0) == -1) {
                            perror("Error sending data to device");
                            close(userSocket);
                            exit(EXIT_FAILURE);
                        }

                        string choice;
                        cout << "Enable sensor failure alert? (yes/no): ";
                        cin >> choice;
                        objd.sensorFailureAlert = (choice == "yes" || choice == "Yes" || choice == "YES");

                        cout << "\nUpdated Alert Settings:" << endl;
                        cout << "Low Glucose Alert: " << objd.lowGlucoseAlert << " mg/dL" << endl;
                        cout << "High Glucose Alert: " << objd.highGlucoseAlert << " mg/dL" << endl;
                        cout << "Sensor Failure Alert: " << (objd.sensorFailureAlert ? "Enabled" : "Disabled") << endl;
                        this_thread::sleep_for(chrono::seconds(2));
                    }
                    else{
                        cout<<"Invalid choice."<<endl;
                    }

            }

            if(selection==6){
                vector<Database> profiles; 
                bool whileLoop=true;

                while (whileLoop) {
                    cout<< "Insulin Pump Profile Menu:" <<endl;
                    cout<< "1. Create New Profile" <<endl;
                    cout<< "2. List Existing Profiles" <<endl;
                    cout<< "3. Exit" <<endl;
                    cout<< "Enter your choice: ";

                    int choice;
                    cin >> choice;

                    if(send(userSocket,&choice, sizeof(choice), 0)==-1){
                    perror("Error sending data to device");
                    close(userSocket);
                    exit(EXIT_FAILURE);
                    }

                    switch (choice) {
                        case 1:
                            {
                                Database newProfile;
                                cout << "Enter profile name: ";
                                cin.ignore(); // Clear newline character from previous input
                                getline(cin, newProfile.name);
                                cout<<"Enter basal insulin rate (units per hour): ";
                                cin>>newProfile.basalRate;
                                cout<<"Enter insulin-to-carb ratio (units per gram): ";
                                cin>>newProfile.insulinToCarbRatio;

                                profiles.push_back(newProfile);
                                cout << "Profile '" << newProfile.name << "' created and saved." << endl;
                                this_thread::sleep_for(chrono::seconds(1));
                            }
                            break;

                        case 2:
                            if (profiles.empty()) {
                                cout << "No profiles created yet." << endl;
                                this_thread::sleep_for(chrono::seconds(2));
                            } 
                            else {
                                    cout << "Existing Profiles:" << endl;
                                    for (const Database& profile : profiles) {
                                        cout << "Name: " << profile.name << endl;
                                        cout << "Basal Rate: " << profile.basalRate << " units/hour" <<endl;
                                        cout << "Insulin-to-Carb Ratio: " << profile.insulinToCarbRatio << " units/gram" << endl;
                                        cout << "------------------------" <<endl;
                                        this_thread::sleep_for(chrono::seconds(2));
                                    }
                                }
                            break;

                        case 3:
                            cout << "Exiting." <<endl;
                            whileLoop=false;
                            break;

                        default: cout << "Invalid choice. Please enter a valid number." <<endl;
                    }
                }
            }
            if(selection==7){
                cout<<"---Connection Status---";
                       
                Communication obj;
                bool program=true;
                       
                while (program) {
                        cout << "\nMain Menu:" <<endl;
                        cout << "1. Connect Insulin Pump" <<endl;
                        cout << "2. Connect CGM" <<endl;
                        cout << "3. Connect Controller" <<endl;
                        cout << "4. Disconnect Insulin Pump" <<endl;
                        cout << "5. Disconnect CGM" <<endl;
                        cout << "6. Disconnect Controller" <<endl;
                        cout << "7. Display Connection Status" <<endl;
                        cout << "8. Exit" <<endl;
                        cout << "Enter your choice: ";

                        int choice;
                        cin >> choice;

                        switch (choice) {
                                case 1:
                                        obj.insulinPumpConnected = true;
                                        cout<<"connecting";
                                        this_thread::sleep_for(chrono::seconds(1));
                                        cout<<endl;
                                        cout << "Insulin Pump connected." <<endl;
                                        this_thread::sleep_for(chrono::seconds(1));
                                    break;

                                case 2:
                                        obj.cgmConnected = true;
                                        cout<<"connecting";
                                        cout<<endl;
                                        cout << "CGM connected." <<endl;
                                        this_thread::sleep_for(chrono::seconds(1));
                                        break;

                                case 3:
                                        obj.controllerConnected = true;
                                        cout<<"connecting";
                                        cout<<endl;
                                        cout << "Controller connected." <<endl;
                                        this_thread::sleep_for(chrono::seconds(1));
                                        break;

                                case 4:
                                        obj.insulinPumpConnected = false;
                                        cout<<"disconnecting";
                                        cout<<endl;
                                        cout << "Insulin Pump disconnected."<<endl;
                                        this_thread::sleep_for(chrono::seconds(1));
                                    break;

                                   case 5:
                                            obj.cgmConnected = false;
                                            cout<<"disconnecting";
                                            cout<<endl;
                                            cout << "CGM disconnected." <<endl;
                                            this_thread::sleep_for(chrono::seconds(1));
                                    break;

                                   case 6:
                                            obj.controllerConnected = false;
                                            cout<<"disconnecting";
                                            cout<<endl;
                                            cout << "Controller disconnected." <<endl;
                                            this_thread::sleep_for(chrono::seconds(1));
                                    break;

                                   case 7:
                                            obj.displayConnectionStatus();
                                    break;

                                   case 8:
                                            cout << "Exiting" <<endl;
                                            program=false;
                                            break;
                                   default:
                                       cout << "Invalid number. Please enter a valid number." <<endl;
                               }
                           }
            }
            else if (selection==8){
                cout<<"---Support And Help---"<<endl;
                cout<<endl;
                cout<<"*)You can use my software requirements specification document for deeper understanding the content***"<<endl;
                cout<<endl;
                cout<<"*)Help Communication Info: ********@gmail.com"<<endl;
                cout<<endl;
                cout<<"!!!!!!Warning!!!!!!\nPlease do not use this program as a part of an insulin pump system software.\nThis code programmed for only self-educating purposes.\nHowever u can inspire from the code for your own purposes. "<<endl;
                cout<<endl;
                this_thread::sleep_for(chrono::seconds(5));
            }
            
        }
            cout<<"------------"<<endl;
            cout<<"| Good Bye |"<<endl;
            cout<<"------------"<<endl;
            exit (0);
         }

        else if (strcmp(buffer, "off") == 0){
            cout<<"------------"<<endl;
            cout<<"| Good Bye |"<<endl;
            cout<<"------------"<<endl;
            exit (0);
        }
        
    close(userSocket);

    return 0;
}

