#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "bank.dat"

struct Account
{
    int accountNumber;
    char name[50];
    double balance;
};

// Function declarations
void createAccount();
void depositMoney();
void withdrawMoney();
void balanceEnquiry();
void displayAccounts();
int accountExists(int accNo);

// Check whether account exists
int accountExists(int accNo)
{
    FILE *fp;
    struct Account acc;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return 0;

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        if (acc.accountNumber == accNo)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Create a new account
void createAccount()
{
    FILE *fp;
    struct Account acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accountNumber);

    if (accountExists(acc.accountNumber))
    {
        printf("\nAccount already exists!\n");
        return;
    }

    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", acc.name);

    printf("Enter Initial Deposit: ");
    scanf("%lf", &acc.balance);

    if (acc.balance < 0)
    {
        printf("\nInvalid amount!\n");
        return;
    }

    fp = fopen(FILE_NAME, "ab");

    if (fp == NULL)
    {
        printf("File opening error!\n");
        return;
    }

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("\nAccount Created Successfully!\n");
}

// Deposit money
void depositMoney()
{
    FILE *fp;
    struct Account acc;
    int accNo, found = 0;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL)
    {
        printf("\nNo account records found!\n");
        return;
    }

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        if (acc.accountNumber == accNo)
        {
            found = 1;

            printf("Enter Deposit Amount: ");
            scanf("%lf", &amount);

            if (amount <= 0)
            {
                printf("\nInvalid deposit amount!\n");
                break;
            }

            acc.balance += amount;

            fseek(fp, -(long)sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);

            printf("\nAmount Deposited Successfully!");
            printf("\nUpdated Balance: %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

// Withdraw money
void withdrawMoney()
{
    FILE *fp;
    struct Account acc;
    int accNo, found = 0;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL)
    {
        printf("\nNo account records found!\n");
        return;
    }

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        if (acc.accountNumber == accNo)
        {
            found = 1;

            printf("Enter Withdrawal Amount: ");
            scanf("%lf", &amount);

            if (amount <= 0)
            {
                printf("\nInvalid withdrawal amount!\n");
            }
            else if (amount > acc.balance)
            {
                printf("\nInsufficient Balance!\n");
            }
            else
            {
                acc.balance -= amount;

                fseek(fp, -(long)sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);

                printf("\nWithdrawal Successful!");
                printf("\nRemaining Balance: %.2lf\n", acc.balance);
            }

            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

// Check account balance
void balanceEnquiry()
{
    FILE *fp;
    struct Account acc;
    int accNo, found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nNo account records found!\n");
        return;
    }

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        if (acc.accountNumber == accNo)
        {
            found = 1;

            printf("\nAccount Holder: %s", acc.name);
            printf("\nAccount Number: %d", acc.accountNumber);
            printf("\nAvailable Balance: Rs. %.2lf\n", acc.balance);

            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

// Display all accounts
void displayAccounts()
{
    FILE *fp;
    struct Account acc;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nNo account records found!\n");
        return;
    }

    printf("\n------ ALL BANK ACCOUNTS ------\n");

    while (fread(&acc, sizeof(acc), 1, fp))
    {
        printf("\nAccount Number : %d", acc.accountNumber);
        printf("\nAccount Holder : %s", acc.name);
        printf("\nBalance        : Rs. %.2lf\n", acc.balance);
        printf("-------------------------------\n");
    }

    fclose(fp);
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n     BANK MANAGEMENT SYSTEM");
        printf("\n================================");
        printf("\n1. Create New Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Balance Enquiry");
        printf("\n5. Display All Accounts");
        printf("\n6. Exit");
        printf("\n================================");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                balanceEnquiry();
                break;

            case 5:
                displayAccounts();
                break;

            case 6:
                printf("\nThank You for Using Our Bank!");
                printf("\nExiting Program...\n");
                break;

            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while (choice != 6);

    return 0;
}