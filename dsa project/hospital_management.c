
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store patient information
typedef struct {
    int id;
    int age;
    char name[60];
    char gender[15];
    char disease[60];
    char doctor[60];
} PatientInfo;

// Node of the linked list
typedef struct Patient {
    PatientInfo info;
    struct Patient *next;
} Patient;

// Head pointer of the linked list
Patient *head = NULL;


// Function to safely read an integer
int readInteger(char message[]) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error. Please try again.\n");
            clearerr(stdin);
            continue;
        }

        value = strtol(input, &end, 10);

        if (end == input || (*end != '\n' && *end != '\0')
            || value < 1 || value > 1000000) {
            printf("Please enter a valid positive number.\n");
            continue;
        }

        return (int)value;
    }
}


// Function to read text input
void readText(char message[], char destination[], int size) {
    while (1) {
        printf("%s", message);

        if (fgets(destination, size, stdin) == NULL) {
            destination[0] = '\0';
            continue;
        }

        destination[strcspn(destination, "\n")] = '\0';

        if (strlen(destination) == 0) {
            printf("This field cannot be empty.\n");
            continue;
        }

        if (strchr(destination, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        break;
    }
}


// Function to search for a patient by ID
Patient *searchPatient(int id) {
    Patient *current = head;

    while (current != NULL) {
        if (current->info.id == id) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}


// Function to add a new patient
void addPatient() {
    Patient *newPatient;

    printf("\n========== ADD NEW PATIENT ==========\n");

    int id = readInteger("Enter Patient ID: ");

    if (searchPatient(id) != NULL) {
        printf("\nThis Patient ID already exists!\n");
        return;
    }

    newPatient = (Patient *)malloc(sizeof(Patient));

    if (newPatient == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newPatient->info.id = id;

    readText("Enter Patient Name: ",
             newPatient->info.name, 60);

    newPatient->info.age =
        readInteger("Enter Patient Age: ");

    readText("Enter Gender: ",
             newPatient->info.gender, 15);

    readText("Enter Disease: ",
             newPatient->info.disease, 60);

    readText("Enter Doctor Name: ",
             newPatient->info.doctor, 60);

    newPatient->next = NULL;

    // Insert patient at the end of the linked list
    if (head == NULL) {
        head = newPatient;
    } else {
        Patient *temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newPatient;
    }

    printf("\nPatient record added successfully!\n");
}


// Function to display all patient records
void displayPatients() {
    Patient *temp = head;

    if (head == NULL) {
        printf("\nNo patient records available.\n");
        return;
    }

    printf("\n================ PATIENT RECORDS ================\n");

    printf("%-8s %-18s %-6s %-12s %-18s %-18s\n",
           "ID", "Name", "Age", "Gender", "Disease", "Doctor");

    printf("---------------------------------------------------------------"
           "----------------\n");

    while (temp != NULL) {
        printf("%-8d %-18s %-6d %-12s %-18s %-18s\n",
               temp->info.id,
               temp->info.name,
               temp->info.age,
               temp->info.gender,
               temp->info.disease,
               temp->info.doctor);

        temp = temp->next;
    }

    printf("===============================================================\n");
}


// Function to search and display a patient
void searchByID() {
    int id = readInteger("\nEnter Patient ID to search: ");

    Patient *result = searchPatient(id);

    if (result == NULL) {
        printf("\nPatient record not found!\n");
        return;
    }

    printf("\n========== PATIENT FOUND ==========\n");
    printf("Patient ID : %d\n", result->info.id);
    printf("Name       : %s\n", result->info.name);
    printf("Age        : %d\n", result->info.age);
    printf("Gender     : %s\n", result->info.gender);
    printf("Disease    : %s\n", result->info.disease);
    printf("Doctor     : %s\n", result->info.doctor);
}


// Function to sort patients alphabetically by name
void sortPatients() {
    if (head == NULL || head->next == NULL) {
        printf("\nNot enough records to sort.\n");
        return;
    }

    Patient *current;
    PatientInfo temp;
    int swapped;

    do {
        swapped = 0;
        current = head;

        while (current->next != NULL) {

            if (strcmp(current->info.name,
                       current->next->info.name) > 0) {

                temp = current->info;
                current->info = current->next->info;
                current->next->info = temp;

                swapped = 1;
            }

            current = current->next;
        }

    } while (swapped);

    printf("\nPatient records sorted alphabetically!\n");
}


// Function to update patient details
void updatePatient() {
    int id = readInteger("\nEnter Patient ID to update: ");

    Patient *temp = searchPatient(id);

    if (temp == NULL) {
        printf("\nPatient record not found!\n");
        return;
    }

    printf("\nEnter updated details:\n");

    readText("New Patient Name: ",
             temp->info.name, 60);

    temp->info.age =
        readInteger("New Patient Age: ");

    readText("New Gender: ",
             temp->info.gender, 15);

    readText("New Disease: ",
             temp->info.disease, 60);

    readText("New Doctor Name: ",
             temp->info.doctor, 60);

    printf("\nPatient details updated successfully!\n");
}


// Function to delete a patient record
void deletePatient() {
    int id = readInteger("\nEnter Patient ID to delete: ");

    Patient *current = head;
    Patient *previous = NULL;

    while (current != NULL && current->info.id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("\nPatient record not found!\n");
        return;
    }

    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);

    printf("\nPatient record deleted successfully!\n");
}


// Function to count total patients
void countPatients() {
    Patient *temp = head;
    int count = 0;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    printf("\nTotal registered patients: %d\n", count);
}


// Function to free memory before exiting
void freeMemory() {
    Patient *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}


// Main function
int main() {
    int choice;

    printf("\n");
    printf("============================================\n");
    printf("       HOSPITAL MANAGEMENT SYSTEM           \n");
    printf("============================================\n");

    do {
        printf("\n--------------- MAIN MENU ----------------\n");
        printf("1. Add New Patient\n");
        printf("2. Display All Patients\n");
        printf("3. Search Patient by ID\n");
        printf("4. Sort Patients by Name\n");
        printf("5. Update Patient Details\n");
        printf("6. Delete Patient Record\n");
        printf("7. Count Total Patients\n");
        printf("8. Exit\n");
        printf("-------------------------------------------\n");

        choice = readInteger("Enter your choice: ");

        switch (choice) {

            case 1:
                addPatient();
                break;

            case 2:
                displayPatients();
                break;

            case 3:
                searchByID();
                break;

            case 4:
                sortPatients();
                break;

            case 5:
                updatePatient();
                break;

            case 6:
                deletePatient();
                break;

            case 7:
                countPatients();
                break;

            case 8:
                freeMemory();
                printf("\nThank you for using Hospital Management System!\n");
                printf("Program closed successfully.\n");
                break;

            default:
                printf("\nInvalid choice! Please select 1 to 8.\n");
        }

    } while (choice != 8);

    return 0;
}
