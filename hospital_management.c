#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

int no_double_ID(char *id){
    
    FILE*fp = fopen("patients_data.txt","r");
    if(fp == NULL){
        
        return 0;
    }
    
    char line[300];
    char double_ID[100];
    
    while(fgets(line,sizeof(line),fp)){
        
        sscanf(line,"%[^,],",double_ID);
        if(strcmp(id, double_ID) == 0){
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
void add_patient() {
    char Patient_ID[100], First_Name[100], Last_Name[100], Contact_Number[100], Gender;
    int Age;

    printf("Enter the patient information\n");

while(1){
    printf("Enter the Patient ID: ");
    scanf("%s", Patient_ID);
    if(no_double_ID(Patient_ID)){
        
        printf("Already this patient ID is exist.Please enter new ID.\n");
    }
    else{
        break;
    }
}    

    printf("Enter the First Name: ");
    scanf("%s", First_Name);

    printf("Enter the Last Name: ");
    scanf("%s", Last_Name);

    printf("Enter the Age: ");
    scanf("%d", &Age);

    printf("Enter the Gender (M/F): ");
    scanf(" %c", &Gender);

    printf("Enter Contact Number: ");
    scanf("%s", Contact_Number);

    FILE *fp = fopen("patients_data.txt", "a");
    if (fp == NULL) {
        printf("Error. Try to open the file again.\n");
        return;
    }

    fprintf(fp, "%s, %s, %s, %d, %c, %s\n", Patient_ID, First_Name, Last_Name, Age, Gender, Contact_Number);
    fclose(fp);
    printf("Patient Information Saved Successfully\n");
}


void schedule_appointment() {
    FILE *fp;
    char appointment_id[10], patient_id[20], date[20], time[30], doctor_name[10];
    char file_appointment_id[10], file_patient_id[20], file_date[20], file_time[30], file_doctor_name[10];
    int crash = 0;

    printf("Enter Appointment ID: ");
    scanf("%s", appointment_id);
    printf("Enter Patient ID: ");
    scanf("%s", patient_id);
    printf("Enter Date (YYYY-MM-DD): ");
    scanf("%s", date);
    printf("Enter Time (e.g. 10:30AM): ");
    scanf("%s", time);
    printf("Enter Doctor's Name: ");
    scanf("%s", doctor_name);

    fp = fopen("appointments.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%s %s %s %s %s", file_appointment_id, file_patient_id, file_date, file_time, file_doctor_name) == 5) {
            if (strcmp(file_date, date) == 0 && strcmp(file_time, time) == 0 && strcmp(file_doctor_name, doctor_name) == 0) {
                crash = 1;
                break;
            }
        }
        fclose(fp);
    }

    if (crash) {
        printf("This appointment slot is already booked. Please choose another time.\n");
        return;
    }

    fp = fopen("appointments.txt", "a");
    if (fp == NULL) {
        printf("Error opening file for appending.\n");
        return;
    }

    fprintf(fp, "%s %s %s %s %s\n", appointment_id, patient_id, date, time, doctor_name);
    fclose(fp);
    printf("Appointment successfully scheduled.\n");
}


void record_visit() {
    char Visit_ID[100], Patient_ID[100], Date[100], Symptoms[100], Diagnosis[100], Medication[100];

    printf("Enter Visit ID: ");
    scanf("%s", Visit_ID);
    printf("Enter Patient ID: ");
    scanf("%s", Patient_ID);
    printf("Enter Date: ");
    scanf("%s", Date);
    printf("Enter Symptoms: ");
    scanf("%s", Symptoms);
    printf("Enter Diagnosis: ");
    scanf("%s", Diagnosis);
    printf("Enter Medication: ");
    scanf("%s", Medication);

    FILE *fp = fopen("visit_records.txt", "a");
    if (fp == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    fprintf(fp, "%s,%s,%s,%s,%s,%s\n", Visit_ID, Patient_ID, Date, Symptoms, Diagnosis, Medication);
    fclose(fp);
    printf("Visit recorded successfully.\n");
}


void search_patients_records() {
    char keyword[100];
    char line[256];
    int found = 0;

    printf("Enter patient Last Name or ID to search: ");
    scanf("%s", keyword);

    FILE *fp = fopen("patients_data.txt", "r");
    if (fp == NULL) {
        printf("Error opening patient file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, keyword)) {
            printf("Patient Match: %s", line);
            found = 1;
        }
    }
    fclose(fp);

    if (!found)
        printf("No patient records matched.\n");
}
void search_appointments_records(){
    char keyword[100];
    char line[256];
    int found = 0;

    printf("\nEnter date to search appointments (YYYY-MM-DD): ");
    scanf("%s", keyword);
    found = 0;
    FILE *fp = fopen("appointments.txt", "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp)) {
            if (strstr(line, keyword)) {
                printf("Appointment: %s", line);
                found = 1;
            }
        }
        fclose(fp);
    }
    if (!found) printf("No appointments found for this date.\n");
}

void search_patient_history(){
    char keyword[100];
    char line[256];
    int found = 0;

    printf("\nEnter Visit ID to search patient's history: ");
    scanf("%s", keyword);
    found = 0;
    FILE *fp = fopen("visit_records.txt", "r");
    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp)) {
            if (strstr(line, keyword)) {
                printf("Appointment: %s", line);
                found = 1;
            }
        }
        fclose(fp);
    }
    if (!found) printf("No appointments found for this date.\n");
}

void Update_info(){
    FILE *temp;
    FILE *fp;
    fp = fopen("patients_data.txt", "r");
    temp = fopen("Short-term.txt", "w");
    if (fp == NULL || temp == NULL)
    {
        printf("Error opening file");
        return;
    }
    char Patient_ID[100], First_Name[100], Last_Name[100], Contact_Number[100], Gender, changer[100];
    int Age, nil = 0;
    printf("Enter Last name or ID to update.");
    scanf("%s", changer);
    while (fscanf(fp, "%[^,], %[^,], %[^,], %d, %c, %[^,\n]\n", Patient_ID, First_Name, Last_Name, &Age, &Gender, Contact_Number) == 6){
        if (strcmp(changer, Patient_ID) == 0 || strcmp(changer, Last_Name) == 0)
        {
            nil = 1;
    while(1){       
            printf("Enter new Patient ID: ");
            scanf("%s", Patient_ID);
            
            if (no_double_ID(Patient_ID)) {
                
        printf("This Patient ID already exists. Please enter a unique ID.\n");
        
    } else {
        
        break;
    }
    
    }
            printf("Enter new First Name: ");
            scanf("%s", First_Name);

            printf("Enter new Last Name: ");
            scanf("%s", Last_Name);

            printf("Enter new Age: ");
            scanf("%d", &Age);

            printf("Enter new Gender (M/F): ");
            scanf(" %c", &Gender);

            printf("Enter Contact Number: ");
            scanf("%s", Contact_Number);
        }
        fprintf(temp, "%s, %s, %s, %d, %c, %s\n", Patient_ID, First_Name, Last_Name, Age, Gender, Contact_Number);
    }
    
    fclose(temp);
    fclose(fp);
    
    remove ("patients_data.txt");
    rename ("Short-term.txt","patients_data.txt");
    
    if (nil)
    {
        printf("Update sucessfully.");
    }
    else
    {
        printf("ID and Last name not found.");
    }
    
}




int main() {
    int option, patient_information, records;

    do {
        printf("\n--- Clinic Management System ---\n");
        printf("1. Patient information\n");
        printf("2. Schedule Appointment\n");
        printf("3. Record Visit\n");
        printf("4. Search Records\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);

        switch(option) {
            
            case 1: 
            printf("1. Add Patient Information\n");
            printf("2. Update Patient Information\n");
            printf("Enter your choice: ");
            scanf("%d", &patient_information);
            switch(patient_information){
                
                case 1:
                
                add_patient();
                
                break;
                
                case 2:
                
                Update_info();
                
                break;
                
                default:
                
                printf("Invalid choice. Please enter 1~2.\n");
            }
             
            break;
            
            case 2: 
            
            schedule_appointment(); 
            
            break;
            
            case 3:
            
            record_visit(); 
            
            break;
            
            case 4:
            
            printf("1. Search Patient's records\n");
            printf("2. Search Appointment records\n");
            printf("3. Search Patient's history\n");
            printf("Enter your choice: ");
            scanf("%d", &records);
            switch(records){
                
                case 1:
                
                search_patients_records();
                
                break;
                
                case 2:
                
                search_appointments_records();
                break;
                
                case 3:
                search_patient_history();
                
                break;
                
                default:
                
                printf("Invalid choice. Please enter 1~3.\n");
            }
            break;
            
            case 5:
            
            printf("Exiting program.\n"); 
            
            break;
            
            default: 
            
            printf("Invalid choice. Please enter 1~5.\n");
        }
    } while(option != 5);

    
    return 0;
}