//SCS3/2499/2025 - Cyril Baraka Onyango
//SCS3/2602/2025 - Marion Miriam Mghoi Nzaka
//SCS3/149971/2025 - Mutinda John Nzioka
//SCS3/150448/2025 - Teddy Ngugi Nderitu

#include <stdio.h>
#include <string.h>

typedef struct{
    int inviteID;

    char visitorName[50];
    char visitorID[15];

    char residentName[50];
    char houseNo[10];

    char status[100];
}Invite ;

#define MAX_INVITES 50 //There can only be a certain number of visitors at a time.


void createInvite() {
    Invite invites[MAX_INVITES];
    int inviteCount = 0;
    FILE *fpointer;

    fpointer = fopen("invites.txt", "r");
    if (fpointer != NULL) {
        while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n",
                      &invites[inviteCount].inviteID,
                      invites[inviteCount].visitorName,
                      invites[inviteCount].visitorID,
                      invites[inviteCount].residentName,
                      invites[inviteCount].houseNo,
                      invites[inviteCount].status) != EOF) {
            inviteCount++;
        }
        fclose(fpointer);
    }

    if (inviteCount >= MAX_INVITES) {
        printf("Maximum number of invites reached.\n");
        return;
    }

    invites[inviteCount].inviteID = inviteCount + 1; 

    printf("Enter resident name: ");
    scanf("%s", invites[inviteCount].residentName);

    printf("Enter house number: ");
    scanf("%s", invites[inviteCount].houseNo);

    printf("Enter visitor name: ");
    scanf("%s", invites[inviteCount].visitorName);

    printf("Enter visitor ID: ");
    scanf("%s", invites[inviteCount].visitorID);

    strcpy(invites[inviteCount].status, "PENDING");

    fpointer = fopen("invites.txt", "a");
    if (fpointer == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fprintf(fpointer, "%d|%s|%s|%s|%s|%s\n",
            invites[inviteCount].inviteID,
            invites[inviteCount].visitorName,
            invites[inviteCount].visitorID,
            invites[inviteCount].residentName,
            invites[inviteCount].houseNo,
            invites[inviteCount].status);

    fclose(fpointer);

    //CONFIRMATION!!!
    printf("Invite created successfully. Invite ID: %d\n",
           invites[inviteCount].inviteID);
}

void viewPendingInvites(){
    FILE *fpointer;
    Invite temp;
    int found=0;

    //Open the invite file  in read mode
    fpointer=fopen("invites.txt","r");

    if(fpointer==NULL){
        printf("\n No invites found\n");
        return;
    }
    printf("\n----PENDING VISITOR INVITES----\n");
    //read line by line
    while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n",&temp.inviteID,temp.visitorName,temp.visitorID,temp.residentName,temp.houseNo,temp.status)!=EOF){
       //only show if status is pending
       if(strcmp(temp.status,"PENDING")==0){
            printf("\nID:%d \nVisitor:%s \nResident:%s\nHouse Number: %s\nStatus: %s\n",temp.inviteID, temp.visitorName, temp.residentName, temp.houseNo, temp.status);
            found=1;
        }
    }
    //notify if nothing was found
    if(found==0){
        printf("There are no pending invites at this time\n");
    }
    //close file
    fclose(fpointer);
}

void checkIn(){
    FILE *fpointer, *temp;
    Invite inv;
    int searchID, found=0;

    printf("Enter Invite ID to check in: ");
    scanf("%d", &searchID);

    fpointer = fopen("invites.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fpointer == NULL || temp == NULL) {
        printf("File error.\n");
        return;
    }

    while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n",
              &inv.inviteID,
              inv.visitorName,
              inv.visitorID,
              inv.residentName,
              inv.houseNo,
              inv.status) != EOF) {

        if (inv.inviteID == searchID && strcmp(inv.status, "PENDING") == 0) {
            strcpy(inv.status, "CHECKED_IN");
            found = 1;
            printf("Visitor %s checked in successfully.\n", inv.visitorName);
        }

       fprintf(temp, "%d|%s|%s|%s|%s|%s\n",
            inv.inviteID,
            inv.visitorName,
            inv.visitorID,
            inv.residentName,
            inv.houseNo,
            inv.status);
    }

    fclose(fpointer);
    fclose(temp);

    remove("invites.txt");
    rename("temp.txt", "invites.txt");

    if (!found) {
        printf("Invite not found or already used.\n");
    }
}

void checkOut(){
    FILE *fpointer, *temp;
    Invite inv;
    int searchID, found = 0;

    printf("Enter Invite ID to check out: ");
    scanf("%d", &searchID);

    fpointer = fopen("invites.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fpointer == NULL || temp == NULL) {
        printf("File error.\n");
        return;
    }

    while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n", &inv.inviteID, inv.visitorName, inv.visitorID, inv.residentName, inv.houseNo, inv.status) == 6){
        if (inv.inviteID == searchID && strcmp(inv.status, "CHECKED_IN") == 0){
            strcpy(inv.status, "CHECKED_OUT");
            found = 1;
            printf("Visitor %s checked out successfully.\n", inv.visitorName);
        }
        fprintf(temp, "%d|%s|%s|%s|%s|%s\n",
            inv.inviteID,
            inv.visitorName,
            inv.visitorID,
            inv.residentName,
            inv.houseNo,
            inv.status);
    }

    fclose(fpointer);
    fclose(temp);
    remove("invites.txt");
    rename("temp.txt", "invites.txt");

    if (!found){
        printf("Invite not found / visitor already checked in / visitor has not checked in yet \n");
    }
}


int main(){
    printf("==============VISITOR INVITE SYSTEM============== \n");
    int choice = 0;

    while (choice != 5){
        printf("\n");
        printf("1. Create Invite \n");
        printf("2. View Pending Invite \n");
        printf("3. Check In Visitor \n");
        printf("4. Check out Visitor \n");
        printf("\n");
        printf("Insert option: ");

        scanf("%d", &choice);

        switch (choice){
        case 1:
            createInvite();
            break;
        case 2:
            viewPendingInvites();
            break;
        case 3:
            checkIn();
            break;
        case 4:
            checkOut();
            break;
        case 5:
            printf("Exiting...");
            break;
        default:
            printf("Invalid choice. Please try again \n");
        }
    }
}

//SCS3/2499/2025 - Cyril Baraka Onyango
//SCS3/2602/2025 - Marion Miriam Mghoi Nzaka
//SCS3/149971/2025 - Mutinda John Nzioka
//SCS3/150448/2025 - Teddy Ngugi Nderitu

#include <stdio.h>
#include <string.h>

typedef struct{
    int inviteID;

    char visitorName[50];
    char visitorID[15];

    char residentName[50];
    char houseNo[10];

    char status[100]; // PENDING CHECKED IN OR CHECKED OUT
}Invite ;

#define MAX_INVITES 50 //There can only be a certain number of visitors at a time.


void createInvite() {
    Invite invites[MAX_INVITES];
    int inviteCount = 0;
    FILE *fpointer;

    //load existing ivites first
    fpointer = fopen("invites.txt", "r");
    if (fpointer != NULL) {
        while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n",
                      &invites[inviteCount].inviteID,
                      invites[inviteCount].visitorName,
                      invites[inviteCount].visitorID,
                      invites[inviteCount].residentName,
                      invites[inviteCount].houseNo,
                      invites[inviteCount].status) != EOF) {
            inviteCount++;
        }
        fclose(fpointer);
    }

    if (inviteCount >= MAX_INVITES) {
        printf("Maximum number of invites reached.\n");
        return;
    }

    // Generate invite id
    invites[inviteCount].inviteID = inviteCount + 1;

    printf("Enter resident name: ");
    scanf("%s", invites[inviteCount].residentName);

    printf("Enter house number: ");
    scanf("%s", invites[inviteCount].houseNo);

    printf("Enter visitor name: ");
    scanf("%s", invites[inviteCount].visitorName);

    printf("Enter visitor ID: ");
    scanf("%s", invites[inviteCount].visitorID);

    // set status to pending
    strcpy(invites[inviteCount].status, "PENDING");

    fpointer = fopen("invites.txt", "a");
    if (fpointer == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fprintf(fpointer, "%d|%s|%s|%s|%s|%s\n",
            invites[inviteCount].inviteID,
            invites[inviteCount].visitorName,
            invites[inviteCount].visitorID,
            invites[inviteCount].residentName,
            invites[inviteCount].houseNo,
            invites[inviteCount].status);

    fclose(fpointer);

    printf("Invite created successfully. Invite ID: %d\n",
           invites[inviteCount].inviteID);
}

void viewPendingInvites(){
    FILE *fpointer;
    Invite temp;
    int found=0;

    fpointer=fopen("invites.txt","r");

    if(fpointer==NULL){
        printf("\n No invites found\n");
        return;
    }
    printf("\n----PENDING VISITOR INVITES----\n");
    while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n",&temp.inviteID,temp.visitorName,temp.visitorID,temp.residentName,temp.houseNo,temp.status)!=EOF){
       if(strcmp(temp.status,"PENDING")==0){
            printf("\nID:%d \nVisitor:%s \nResident:%s\nHouse Number: %s\nStatus: %s\n",temp.inviteID, temp.visitorName, temp.residentName, temp.houseNo, temp.status);
            found=1;
        }
    }
    if(found==0){
        printf("There are no pending invites at this time\n");
    }
    fclose(fpointer);
}

void checkIn(){
    FILE *fpointer, *temp;
    Invite inv;
    int searchID, found=0;

    printf("Enter Invite ID to check in: ");
    scanf("%d", &searchID);

    fpointer = fopen("invites.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fpointer == NULL || temp == NULL) {
        printf("File error.\n");
        return;
    }

    while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n",
              &inv.inviteID,
              inv.visitorName,
              inv.visitorID,
              inv.residentName,
              inv.houseNo,
              inv.status) != EOF) {

        if (inv.inviteID == searchID && strcmp(inv.status, "PENDING") == 0) {
            strcpy(inv.status, "CHECKED_IN");
            found = 1;
            printf("Visitor %s checked in successfully.\n", inv.visitorName);
        }

       fprintf(temp, "%d|%s|%s|%s|%s|%s\n",
            inv.inviteID,
            inv.visitorName,
            inv.visitorID,
            inv.residentName,
            inv.houseNo,
            inv.status);
    }

    fclose(fpointer);
    fclose(temp);

    remove("invites.txt");
    rename("temp.txt", "invites.txt");

    if (!found) {
        printf("Invite not found or already used.\n");
    }
}

void checkOut(){
    FILE *fpointer, *temp;
    Invite inv;
    int searchID, found = 0;

    printf("Enter Invite ID to check out: ");
    scanf("%d", &searchID);

    fpointer = fopen("invites.txt", "r");
    temp = fopen("temp.txt", "w");

    if (fpointer == NULL || temp == NULL) {
        printf("File error.\n");
        return;
    }

    while (fscanf(fpointer, "%d|%49[^|]|%14[^|]|%49[^|]|%9[^|]|%99s\n", &inv.inviteID, inv.visitorName, inv.visitorID, inv.residentName, inv.houseNo, inv.status) == 6){
        if (inv.inviteID == searchID && strcmp(inv.status, "CHECKED_IN") == 0){
            strcpy(inv.status, "CHECKED_OUT");
            found = 1;
            printf("Visitor %s checked out successfully.\n", inv.visitorName);
        }
        fprintf(temp, "%d|%s|%s|%s|%s|%s\n",
            inv.inviteID,
            inv.visitorName,
            inv.visitorID,
            inv.residentName,
            inv.houseNo,
            inv.status);
    }

    fclose(fpointer);
    fclose(temp);
    remove("invites.txt");
    rename("temp.txt", "invites.txt");

    if (!found){
        printf("Invite not found / visitor already checked in / visitor has not checked in yet \n");
    }
}


int main(){
    printf("==============VISITOR INVITE SYSTEM============== \n");
    int choice = 0;

    while (choice != 5){
        printf("\n");
        printf("1. Create Invite \n");
        printf("2. View Pending Invite \n");
        printf("3. Check In Visitor \n");
        printf("4. Check out Visitor \n");
        printf("\n");
        printf("Insert option: ");

        scanf("%d", &choice);

        switch (choice){
        case 1:
            createInvite();
            break;
        case 2:
            viewPendingInvites();
            break;
        case 3:
            checkIn();
            break;
        case 4:
            checkOut();
            break;
        case 5:
            printf("Exiting...");
            break;
        default:
            printf("Invalid choice. Please try again \n");
        }
    }
}

//GITHUB LINK
//https://github.com/Cyril-UON/group_project

