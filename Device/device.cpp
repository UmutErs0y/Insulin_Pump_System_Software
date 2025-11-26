#include <iostream>
#include <cstring>
#include <cstdlib>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string>
#include <stdlib.h>

// ---------------------------------------------------------------------------
// NOTE:
// This code is a simplified educational example of a socket-based "device"
// for an insulin pump–style system. It MUST NOT be used in any real medical
// context. It was written for learning purposes only.
// ---------------------------------------------------------------------------

const int PORT = 8080;

int main() {
    int deviceSocket, userSocket;
    struct sockaddr_in deviceAddr, userAddr;
    socklen_t addrLen = sizeof(struct sockaddr_in);

    deviceSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (deviceSocket == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    memset(&deviceAddr, 0, sizeof(deviceAddr));
    deviceAddr.sin_family = AF_INET;
    deviceAddr.sin_port = htons(PORT);
    deviceAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(deviceSocket, (struct sockaddr *)&deviceAddr, sizeof(deviceAddr)) == -1) {
        perror("Error binding socket");
        close(deviceSocket);
        exit(EXIT_FAILURE);
    }

    if (listen(deviceSocket, 5) == -1) {
        perror("Error listening for connections");
        close(deviceSocket);
        exit(EXIT_FAILURE);
    }

    std::cout << "device listening on port " << PORT << std::endl;

    userSocket = accept(deviceSocket, (struct sockaddr *)&userAddr, &addrLen);
    if (userSocket == -1) {
        perror("Error accepting connection");
        close(deviceSocket);
        exit(EXIT_FAILURE);
    }

    else 
    std::cout<<"User is connected"<<std::endl;

    char buffer[1024];
    
        memset(buffer, 0, sizeof(buffer));
        int bytesRead = recv(userSocket, buffer, sizeof(buffer), 0);
        if (bytesRead == -1) {
            std::cerr << "Error: Reading from user failed." << std::endl;
        }

        std::cout << "User: " << buffer << std::endl;

        int selection;
            if (recv(userSocket, &selection, sizeof(selection), 0) == -1) {
                perror("Error receiving data from user");
                close(userSocket);
                close(deviceSocket);
                exit(EXIT_FAILURE);
             }
             std::cout<<"User: "<<selection<<std::endl;

        if(strcmp(buffer, "wake") == 0){

            for(int i; selection!=9; i++){
             
                if(selection==2){
                char subSelection[1024];

                memset(subSelection, 0, sizeof(subSelection));
                int bytesRead = recv(userSocket, subSelection, sizeof(subSelection), 0);
                if (bytesRead == -1) {
                    std::cerr << "Error: Reading from user failed." << std::endl;
                }
                    std::cout << "User: " << subSelection << std::endl;
                    int x,y,z;

                    if(subSelection[0]=='a'){
                        x=5;
                       if(send(userSocket, &x, sizeof(x), 0) == -1){
                          perror("Error sending data to user");
                          close(userSocket);
                          close(deviceSocket);
                          exit(EXIT_FAILURE);
                        }
                    }

                    if(subSelection[0]=='b'){
                        y=90;
                       if(send(userSocket, &y, sizeof(y), 0) == -1){
                          perror("Error sending data to user");
                          close(userSocket);
                          close(deviceSocket);
                          exit(EXIT_FAILURE);
                        }    
                    }

                    if(subSelection[0]=='c'){
                        z=40;
                       if(send(userSocket, &z, sizeof(z), 0) == -1){
                          perror("Error sending data to user");
                          close(userSocket);
                          close(deviceSocket);
                          exit(EXIT_FAILURE);
                        }    
                    }
            }

            if(selection==3){
                double carbs;
                if(recv(userSocket, &carbs, sizeof(carbs), 0)==-1){
                   perror("Error receiving data from user");
                   close(userSocket);
                   close(deviceSocket);
                   exit(EXIT_FAILURE);
                }
                double bolus=carbs*0.1;

                if(send(userSocket, &bolus, sizeof(bolus), 0) == -1){
                   perror("Error sending data to user");
                   close(userSocket);
                   close(deviceSocket);
                   exit(EXIT_FAILURE);
                }
                std::cout << "Bolus calculation completed: " << bolus << std::endl;
                
             }
             if(selection==4){
                double basal_rate=1;

                if(send(userSocket, &basal_rate, sizeof(basal_rate), 0) == -1){
                   perror("Error sending data to user");
                   close(userSocket);
                   close(deviceSocket);
                   exit(EXIT_FAILURE);
                }

                if(recv(userSocket, &basal_rate, sizeof(basal_rate), 0)==-1){
                   perror("Error receiving data from user");
                   close(userSocket);
                   close(deviceSocket);
                   exit(EXIT_FAILURE);
                }

                std::cout << "New basal rate: " << basal_rate << std::endl;

             } 

             if(selection==5){
                
                double lowGlucoseAlert = 70.0; 
                double highGlucoseAlert = 180.0;
                bool running= true;
                double glucoseLevel;

                if(send(userSocket, &lowGlucoseAlert, sizeof(lowGlucoseAlert), 0) == -1){
                   perror("Error sending data to user");
                   close(userSocket);
                   close(deviceSocket);
                   exit(EXIT_FAILURE);
                }
                std::cout<<"Low Glucose Alert threshold sended as "<<lowGlucoseAlert<<"mg/dl"<<std::endl;

                if(send(userSocket, &highGlucoseAlert, sizeof(highGlucoseAlert), 0) == -1){
                    perror("Error sending data to user");
                    close(userSocket);
                    close(deviceSocket);
                    exit(EXIT_FAILURE);
                }
                std::cout<<"High Glucose Alert threshold sended as "<<highGlucoseAlert<<"mg/dl"<<std::endl;

                

                    int choice_;
                    if(recv(userSocket, &choice_,sizeof(choice_), 0) == -1){
                           perror("Error receiving data from user");
                           close(userSocket);
                           close(deviceSocket);
                           exit(EXIT_FAILURE);
                    }
                    std::cout<<"User: "<<choice_<<std::endl;

                    if (choice_ == 1) {
                        if (recv(userSocket, &glucoseLevel, sizeof(glucoseLevel), 0) == -1) {
                            perror("Error receiving data from user");
                            close(userSocket);
                            close(deviceSocket);
                            exit(EXIT_FAILURE);
                        }
                    std::cout << "Received blood glucose level: " << glucoseLevel << " mg/dl" << std::endl;

                        if (glucoseLevel >= highGlucoseAlert) {
                            std::cout << "HIGH" << std::endl;
                            const char* message = "WARNING: HIGH BLOOD GLUCOSE !";
                            send(userSocket, message, strlen(message), 0);
                        } 
                        else if (glucoseLevel <= lowGlucoseAlert) {
                            std::cout << "LOW" << std::endl;
                            const char* message = "WARNING: LOW BLOOD GLUCOSE !";
                            send(userSocket, message, strlen(message), 0);
                        } 
                        
                    } 
                    else if (choice_ == 2) {
                        if (recv(userSocket, &lowGlucoseAlert, sizeof(lowGlucoseAlert), 0) == -1) {
                            perror("Error receiving data from user");
                            close(userSocket);
                            close(deviceSocket);
                            exit(EXIT_FAILURE);
                        }
                        std::cout << "New low Glucose Alert threshold is " << lowGlucoseAlert << " mg/dl" << std::endl;

                        if (recv(userSocket, &highGlucoseAlert, sizeof(highGlucoseAlert), 0) == -1) {
                            perror("Error receiving data from user");
                            close(userSocket);
                            close(deviceSocket);
                            exit(EXIT_FAILURE);
                        }
                        std::cout << "New high Glucose Alert threshold is " << highGlucoseAlert << " mg/dl" << std::endl;
                    }
             }
             if(selection==6){

                int choice;

                if (recv(userSocket, &selection, sizeof(selection), 0) == -1) {
                    perror("Error receiving data from user");
                    close(userSocket);
                    close(deviceSocket);
                    exit(EXIT_FAILURE);
                }

             }
        
             if(recv(userSocket, &selection, sizeof(selection), 0) == -1) {
                perror("Error receiving data from user");
                close(userSocket);
                close(deviceSocket);
                exit(EXIT_FAILURE);
                }
                std::cout<<"User: "<<selection<<std::endl;

            }
        }
            
        else if(strcmp(buffer, "off") == 0){
            std::cout<<"User is disconnected"<<std::endl;
            exit (0);
            }
            
    close(userSocket);
    close(deviceSocket);

    return 0;
}
