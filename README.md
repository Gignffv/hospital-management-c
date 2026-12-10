# Hospital Management System

A C console application for managing clinic records. It can add and update patient records, schedule appointments, log visits, and search records. It checks for duplicate patient IDs and appointment conflicts.

## Build and run

From the repository directory, compile with a C compiler and run the program.

```sh
cc -std=c11 hospital_management.c -o hospital-management
./hospital-management
```

The program saves its records in local text files in the directory where it runs. Use sample data when trying it out.
