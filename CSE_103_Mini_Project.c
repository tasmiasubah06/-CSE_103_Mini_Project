/* ==========================================================
   SPACE MISSION CONTROL SIMULATOR
   ========================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define CREW_SIZE 4

/* ---------------- DATA STRUCTURES ---------------- */

struct CrewMember {
    char role[20];
    char name[50];
    int health;       // 0-100
    int stressLevel;  // 0-100
    int sleepHours;
    int workingHours;
};

struct Fuel {
    float mainFuel;    // percentage
    float reserveFuel; // percentage
};

struct Status {
    float altitude;     // km
    float velocity;      // km/h
    float oxygen;        // percentage
    float power;          // percentage
    float cabinTemp;      // Celsius
    float distFromEarth;  // km
    float distToDest;     // km
    int   missionTime;    // minutes
    char  systemHealth[20];
};
struct Mission {
    int missionID;

    char missionName[50];
    char rocketName[50];
    char commanderName[50];
    int  destination;
    int  duration;
    char launchDate[20];

    struct CrewMember crew[CREW_SIZE];
    struct Fuel fuel;
    struct Status status;

    int missionStarted;
    int missionAborted;
    int missionCompleted;
    char weather[20];
    float signalStrength;
};

struct Mission mission;
int missionExists = 0;
int nextMissionID = 1001;

/* ---------------- MISSION LOG ---------------- */

void writeLog(const char *event) {
    FILE *fp = fopen("mission_log.txt", "a");
    if (fp == NULL) return;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    fprintf(fp, "[%02d:%02d:%02d] %s\n", t->tm_hour, t->tm_min, t->tm_sec, event);
    fclose(fp);
}

const char* destinationName(int d) {
    switch (d) {
        case 1: return "Moon";
        case 2: return "Mars";
        case 3: return "ISS";
        case 4: return "Satellite Orbit";
        default: return "Unknown";
    }
}

void pause_() {
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

/* ---------------- 1. CREATE MISSION ---------------- */
void createMission()
{
    mission.missionID = nextMissionID++;

    printf("\n===== CREATE NEW MISSION =====\n");

    printf("Mission Name     : ");
    fgets(mission.missionName, 50, stdin);
    mission.missionName[strcspn(mission.missionName, "\n")] = '\0';

    printf("Rocket Name      : ");
    fgets(mission.rocketName, 50, stdin);
    mission.rocketName[strcspn(mission.rocketName, "\n")] = '\0';

    printf("Commander Name   : ");
    fgets(mission.commanderName, 50, stdin);
    mission.commanderName[strcspn(mission.commanderName, "\n")] = '\0';

    printf("\nSelect Destination:\n");
    printf("1. Moon\n");
    printf("2. Mars\n");
    printf("3. ISS\n");
    printf("4. Satellite Orbit\n");

    printf("Choice: ");
    scanf("%d", &mission.destination);
    getchar();

    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    strftime(mission.launchDate,
    sizeof(mission.launchDate),
            "%d-%m-%Y",t);

    printf("Launch Date : %s\n", mission.launchDate);
    printf("Mission Duration (days): ");
    scanf("%d", &mission.duration);
    getchar();


    /* ================= INITIALIZE CREW ================= */

    const char *roles[CREW_SIZE] =
    {
        "Commander",
        "Pilot",
        "Scientist",
        "Engineer"
    };

    for (int i = 0; i < CREW_SIZE; i++)
    {
        strcpy(mission.crew[i].role, roles[i]);

        if (i == 0)
        {
            strcpy(mission.crew[i].name,
                   mission.commanderName);
        }
        else
        {
            sprintf(mission.crew[i].name,
                    "%s-%d",
                    roles[i],
                    i);
        }

        mission.crew[i].health = 100;
        mission.crew[i].stressLevel = 10;
        mission.crew[i].sleepHours = 8;
        mission.crew[i].workingHours = 8;
    }


    /* ================= INITIALIZE FUEL ================= */

    mission.fuel.mainFuel = 100.0;
    mission.fuel.reserveFuel = 100.0;


    /* ================= INITIALIZE STATUS ================= */

    mission.status.altitude = 0;
    mission.status.velocity = 0;
    mission.status.oxygen = 100;
    mission.status.power = 100;
    mission.status.cabinTemp = 22.0;
    mission.status.distFromEarth = 0;

    mission.status.distToDest =
        mission.destination * 50000.0;

    mission.status.missionTime = 0;

    strcpy(mission.status.systemHealth, "Nominal");


    /* ================= OTHER SETTINGS ================= */

    strcpy(mission.weather, "Sunny");

    mission.signalStrength = 100.0;

    mission.missionStarted = 0;
    mission.missionAborted = 0;
    mission.missionCompleted = 0;

    missionExists = 1;


    /* ================= SUCCESS MESSAGE ================= */

    printf("\n========================================\n");
    printf("       MISSION CREATED SUCCESSFULLY\n");
    printf("========================================\n");

    printf("Mission ID    : %d\n",
           mission.missionID);

    printf("Mission Name  : %s\n",
           mission.missionName);

    printf("Rocket Name   : %s\n",
           mission.rocketName);

    printf("Commander     : %s\n",
           mission.commanderName);

    printf("Destination   : %s\n",
           destinationName(mission.destination));

    printf("Duration      : %d days\n",
           mission.duration);


    /* ================= SAVE MISSION HISTORY ================= */

    FILE *history;

    history = fopen("mission_history.txt", "a");

    if (history != NULL)
    {
        fprintf(history,
                "ID: %d | Mission: %s | Rocket: %s | "
                "Commander: %s | Destination: %s | "
                "Duration: %d days\n",

                mission.missionID,
                mission.missionName,
                mission.rocketName,
                mission.commanderName,
                destinationName(mission.destination),
                mission.duration);

        fclose(history);
    }


    /* ================= MISSION LOG ================= */

    writeLog("Mission Created");

    pause_();
}

/* ---------------- 2. LAUNCH SPACECRAFT ---------------- */

void launchSpacecraft() {
    if (!missionExists) {
        printf("\n No mission exists! Create a mission first.\n");
        pause_();
        return;
    }
    if (mission.missionStarted) {
        printf("\n Mission already launched!\n");
        pause_();
        return;
    }

    printf("\n===== LAUNCH SEQUENCE: %s =====\n", mission.rocketName);
    printf("Starting countdown...\n\n");

    for (int t = 10; t >= 1; t--) {
        printf("T-minus %d...\n", t);
        sleep(1);
    }
    printf("\n LIFTOFF!! \n\n");

    printf("Running System Checks...\n");
    int engineOK = (rand() % 10) > 1;       // ~90% pass
    int fuelOK   = mission.fuel.mainFuel > 20;
    int navOK    = (rand() % 10) > 1;
    int commOK   = mission.signalStrength > 20;

    printf("Engine Status     : %s\n", engineOK ? "OK" : "FAILURE");
    printf("Fuel Pressure     : %s\n", fuelOK ? "OK" : "LOW");
    printf("Navigation        : %s\n", navOK ? "OK" : "FAILURE");
    printf("Communication     : %s\n", commOK ? "OK" : "FAILURE");

    if (engineOK && fuelOK && navOK && commOK) {
        printf("\n All systems GO. MISSION STARTED!\n");
        mission.missionStarted = 1;
        mission.status.altitude = 400; // km, arbitrary
        mission.status.velocity = 28000; // km/h orbital speed demo
        strcpy(mission.status.systemHealth, "Nominal");
        writeLog("Launch Successful");
        writeLog("Reached Orbit");
    } else {
        printf("\n System check failed. MISSION ABORTED!\n");
        mission.missionAborted = 1;
        writeLog("Mission Aborted - System Check Failed");
    }

    pause_();
}

/* ---------------- 3. VIEW SPACECRAFT STATUS ---------------- */

void viewStatus() {
    if (!missionExists) {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

     printf("\n===== SPACECRAFT STATUS: %s =====\n",
       mission.rocketName);

     printf("Mission ID        : %d\n", mission.missionID);
     printf("Mission Name      : %s\n", mission.missionName);
     printf("Destination       : %s\n",
          destinationName(mission.destination));

    printf("Altitude          : %.2f km\n", mission.status.altitude);
    printf("Velocity          : %.2f km/h\n", mission.status.velocity);
    printf("Fuel (Main)       : %.2f %%\n", mission.fuel.mainFuel);
    printf("Fuel (Reserve)    : %.2f %%\n", mission.fuel.reserveFuel);
    printf("Oxygen            : %.2f %%\n", mission.status.oxygen);
    printf("Power             : %.2f %%\n", mission.status.power);
    printf("Cabin Temperature : %.2f C\n", mission.status.cabinTemp);
    printf("Distance from Earth : %.2f km\n", mission.status.distFromEarth);
    printf("Distance to %-8s : %.2f km\n", destinationName(mission.destination), mission.status.distToDest);
    printf("System Health     : %s\n", mission.status.systemHealth);
    printf("Mission Time      : %d min\n", mission.status.missionTime);

    pause_();
}
void missionHistory()
{
    FILE *fp;
    char line[300];

    fp = fopen("mission_history.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo mission history found!\n");
        pause_();
        return;
    }

    printf("\n");
    printf("============================================\n");
    printf("             MISSION HISTORY\n");
    printf("============================================\n");

    while (fgets(line, sizeof(line), fp))
    {
        printf("%s", line);
    }

    fclose(fp);

    pause_();
}
void missionProgress()
{
    float totalDistance;
    float coveredDistance;
    float progress;

    if (!missionExists)
    {
        printf("\nNo mission exists. Create a mission first.\n");
        pause_();
        return;
    }

    if (!mission.missionStarted)
    {
        printf("\nMission has not been launched yet.\n");
        pause_();
        return;
    }

    totalDistance =
        mission.status.distFromEarth +
        mission.status.distToDest;

    coveredDistance = mission.status.distFromEarth;

    if (totalDistance > 0)
    {
        progress =
            (coveredDistance / totalDistance) * 100.0;
    }
    else
    {
        progress = 0;
    }

    if (progress > 100)
        progress = 100;

    printf("\n========================================\n");
    printf("          MISSION PROGRESS\n");
    printf("========================================\n");

    printf("Mission ID        : %d\n",
           mission.missionID);

    printf("Mission Name      : %s\n",
           mission.missionName);

    printf("Destination       : %s\n",
           destinationName(mission.destination));

    printf("Distance Covered  : %.2f km\n",
           coveredDistance);

    printf("Distance Remaining: %.2f km\n",
           mission.status.distToDest);

    printf("Mission Progress  : %.2f%%\n",
           progress);

    printf("\nProgress: [");

    int bars = (int)(progress / 5);

    for (int i = 0; i < 20; i++)
    {
        if (i < bars)
            printf("#");
        else
            printf("-");
    }

    printf("]\n");

    printf("========================================\n");

    pause_();
}
/* ---------------- 4. CREW MANAGEMENT ---------------- */

void crewManagement() {
    if (!missionExists) {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

    printf("\n===== CREW MANAGEMENT =====\n");
    printf("%-12s %-15s %-8s %-8s %-8s %-8s\n",
           "Role", "Name", "Health", "Stress", "Sleep", "Work");

    for (int i = 0; i < CREW_SIZE; i++) {
        printf("%-12s %-15s %-8d %-8d %-8d %-8d\n",
               mission.crew[i].role, mission.crew[i].name,
               mission.crew[i].health, mission.crew[i].stressLevel,
               mission.crew[i].sleepHours, mission.crew[i].workingHours);
    }

    printf("\n1. Update Crew Member Stats\n2. Back\nChoice: ");
    int c;
    scanf("%d", &c);
    getchar();

    if (c == 1) {
        printf("\nSelect crew (0-Commander 1-Pilot 2-Scientist 3-Engineer): ");
        int idx;
        scanf("%d", &idx);
        getchar();
        if (idx < 0 || idx >= CREW_SIZE) {
            printf("Invalid index!\n");
            pause_();
            return;
        }
        printf("Sleep Hours   : ");
        scanf("%d", &mission.crew[idx].sleepHours);
        printf("Working Hours : ");
        scanf("%d", &mission.crew[idx].workingHours);
        getchar();

        /* simple simulation logic */
        mission.crew[idx].stressLevel = (mission.crew[idx].workingHours * 5) - (mission.crew[idx].sleepHours * 3);
        if (mission.crew[idx].stressLevel < 0) mission.crew[idx].stressLevel = 0;
        if (mission.crew[idx].stressLevel > 100) mission.crew[idx].stressLevel = 100;

        mission.crew[idx].health = 100 - (mission.crew[idx].stressLevel / 2);

        printf(" Crew stats updated.\n");
        writeLog("Crew Stats Updated");
    }

    pause_();
}
void consumeFuel(float amount)
{
    if (amount <= 0)
        return;

    /* First use main fuel */
    if (mission.fuel.mainFuel >= amount)
    {
        mission.fuel.mainFuel -= amount;
    }
    else
    {
        float remaining;

        remaining = amount - mission.fuel.mainFuel;

        mission.fuel.mainFuel = 0;

        /* Use reserve fuel */
        if (mission.fuel.reserveFuel >= remaining)
        {
            mission.fuel.reserveFuel -= remaining;
        }
        else
        {
            mission.fuel.reserveFuel = 0;

            printf("\n========================================\n");
            printf("       CRITICAL FUEL WARNING!\n");
            printf("========================================\n");
            printf("Main fuel and reserve fuel depleted!\n");

            strcpy(mission.status.systemHealth,
                   "Critical Fuel");

            writeLog("Critical Fuel Warning");
        }
    }

    /* Low fuel warning */
    if (mission.fuel.mainFuel < 15 &&
        mission.fuel.reserveFuel < 15)
    {
        printf("\n FUEL WARNING!\n");
        printf("Fuel level is critically low.\n");

        writeLog("Fuel Warning");
    }
}
void consumeOxygen()
{
    float oxygenUsed;

    if (!missionExists || !mission.missionStarted)
        return;

    oxygenUsed = CREW_SIZE * 0.5;

    mission.status.oxygen -= oxygenUsed;

    if (mission.status.oxygen < 0)
        mission.status.oxygen = 0;

    if (mission.status.oxygen <= 25)
    {
        printf("\n WARNING: OXYGEN LEVEL LOW!\n");

        strcpy(mission.status.systemHealth,
               "Oxygen Warning");

        writeLog("Low Oxygen Warning");
    }
}

void consumePower(float amount)
{
    if (amount <= 0)
        return;

    mission.status.power -= amount;

    if (mission.status.power < 0)
        mission.status.power = 0;

    if (mission.status.power <= 20)
    {
        printf("\n WARNING: POWER LEVEL LOW!\n");

        strcpy(mission.status.systemHealth,
               "Low Power");

        writeLog("Low Power Warning");
    }
}

void randomMissionEvent()
{
    int event;

    if (!mission.missionStarted)
        return;

    event = rand() % 6;

    switch (event)
    {
        case 0:
            printf("\nNo unusual event detected.\n");
            break;

        case 1:
            printf("\n ENGINE OVERHEATING DETECTED!\n");

            mission.status.cabinTemp += 5;

            consumeFuel(5);

            writeLog("Engine Overheating");
            break;

        case 2:
            printf("\n SOLAR STORM DETECTED!\n");

            mission.status.power -= 10;

            if (mission.status.power < 0)
                mission.status.power = 0;

            mission.signalStrength -= 15;

            if (mission.signalStrength < 0)
                mission.signalStrength = 0;

            writeLog("Solar Storm");
            break;

        case 3:
            printf("\n MINOR FUEL LEAK DETECTED!\n");

            consumeFuel(8);

            writeLog("Fuel Leak");
            break;

        case 4:
            printf("\n COMMUNICATION DISTURBANCE!\n");

            mission.signalStrength -= 20;

            if (mission.signalStrength < 0)
                mission.signalStrength = 0;

            writeLog("Communication Disturbance");
            break;

        case 5:
            printf("\n NAVIGATION ERROR DETECTED!\n");

            mission.status.velocity -= 200;

            if (mission.status.velocity < 0)
                mission.status.velocity = 0;

            writeLog("Navigation Error");
            break;
    }
}
void repairSystem()
{
    int choice;

    if (!missionExists)
    {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

    printf("\n========================================\n");
    printf("             REPAIR SYSTEM\n");
    printf("========================================\n");

    printf("1. Repair Engine\n");
    printf("2. Repair Communication\n");
    printf("3. Repair Power System\n");
    printf("4. Cancel\n");

    printf("Choice: ");
    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
        case 1:
            mission.status.cabinTemp = 22;

            consumeFuel(3);

            strcpy(mission.status.systemHealth,
                   "Nominal");

            printf("\n Engine repaired successfully!\n");

            writeLog("Engine Repaired");
            break;

        case 2:
            mission.signalStrength += 30;

            if (mission.signalStrength > 100)
                mission.signalStrength = 100;

            printf("\n Communication system repaired!\n");

            writeLog("Communication Repaired");
            break;

        case 3:
            mission.status.power += 20;

            if (mission.status.power > 100)
                mission.status.power = 100;

            printf("\n Power system repaired!\n");

            writeLog("Power System Repaired");
            break;

        case 4:
            printf("\nRepair cancelled.\n");
            break;

        default:
            printf("\n Invalid choice!\n");
    }

    pause_();
}
/* ---------------- 5. FUEL MANAGEMENT ---------------- */
void fuelManagement()
{
    if (!missionExists)
    {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

    printf("\n===== FUEL MANAGEMENT =====\n");

    printf("Main Fuel     : %.2f %%\n",
           mission.fuel.mainFuel);

    printf("Reserve Fuel  : %.2f %%\n",
           mission.fuel.reserveFuel);


    printf("\n1. Consume Fuel\n");
    printf("2. Transfer Reserve to Main\n");
    printf("3. Back\n");

    printf("Choice: ");

    int c;
    scanf("%d", &c);
    getchar();


    /* ================= CONSUME FUEL ================= */

    if (c == 1)
    {
        float amt;

        printf("Amount to consume (%%): ");
        scanf("%f", &amt);
        getchar();

        if (amt <= 0)
        {
            printf("\n Invalid fuel amount!\n");
        }
        else
        {
            consumeFuel(amt);

            printf("\n Fuel consumed successfully.\n");

            printf("Main Fuel    : %.2f %%\n",
                   mission.fuel.mainFuel);

            printf("Reserve Fuel : %.2f %%\n",
                   mission.fuel.reserveFuel);
        }
    }


    /* ================= TRANSFER FUEL ================= */

    else if (c == 2)
    {
        float amt;

        printf("Amount to transfer from reserve (%%): ");
        scanf("%f", &amt);
        getchar();

        if (amt <= 0)
        {
            printf("\n Invalid amount!\n");
        }
        else if (amt > mission.fuel.reserveFuel)
        {
            printf("\n Not enough reserve fuel!\n");
        }
        else
        {
            mission.fuel.reserveFuel -= amt;
            mission.fuel.mainFuel += amt;

            /* Don't allow main fuel above 100% */

            if (mission.fuel.mainFuel > 100)
            {
                float extra;

                extra = mission.fuel.mainFuel - 100;

                mission.fuel.mainFuel = 100;

                mission.fuel.reserveFuel += extra;
            }

            printf("\n Transferred %.2f%% fuel.\n",
                   amt);

            printf("Main Fuel    : %.2f %%\n",
                   mission.fuel.mainFuel);

            printf("Reserve Fuel : %.2f %%\n",
                   mission.fuel.reserveFuel);
        }
    }


    /* ================= BACK ================= */

    else if (c == 3)
    {
        printf("\nReturning to main menu...\n");
    }

    else
    {
        printf("\n Invalid choice!\n");
    }

    pause_();
}


/* ---------------- 6. NAVIGATION SYSTEM ---------------- */

void navigationSystem()
{
    if (!missionExists)
    {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

    printf("\n===== NAVIGATION SYSTEM =====\n");

    printf("Current Destination: %s\n",
           destinationName(mission.destination));

    printf("Distance Covered  : %.2f km\n",
           mission.status.distFromEarth);

    printf("Distance Remaining: %.2f km\n",
           mission.status.distToDest);

    printf("\n1. Moon\n");
    printf("2. Mars\n");
    printf("3. ISS\n");
    printf("4. Satellite Orbit\n");
    printf("5. Move Spacecraft\n");
    printf("6. Back\n");

    printf("Choice: ");

    int c;
    scanf("%d", &c);
    getchar();


    /* ================= CHANGE DESTINATION ================= */

    if (c >= 1 && c <= 4)
    {
        mission.destination = c;

        mission.status.distFromEarth = 0;
        mission.status.distToDest =
            c * 50000.0;

        printf("\n Course changed to %s\n",
               destinationName(c));

        writeLog("Course Changed");
    }


    /* ================= MOVE SPACECRAFT ================= */

    else if (c == 5)
    {
        float distance;

        if (!mission.missionStarted)
        {
            printf("\n Mission has not been launched yet!\n");
            pause_();
            return;
        }

        printf("\nEnter distance to travel (km): ");
        scanf("%f", &distance);
        getchar();

        if (distance <= 0)
        {
            printf("\n Invalid distance!\n");
        }
        else if (distance > mission.status.distToDest)
        {
            printf("\n You cannot travel beyond the destination!\n");
        }
        else
        {
            /*
               Move spacecraft
            */

            mission.status.distFromEarth += distance;

            mission.status.distToDest -= distance;
            float fuelUsed;

            fuelUsed = 5.0 + (distance / 10000.0);

            consumeFuel(fuelUsed);
            consumeOxygen();
            consumePower(3.0);
            randomMissionEvent();

            /*
               Update velocity
            */

            mission.status.velocity = distance * 10;

            /*
               Update altitude
            */

            mission.status.altitude += distance * 0.01;


            printf("\n========================================\n");
            printf("       SPACECRAFT MOVED SUCCESSFULLY\n");
            printf("========================================\n");

            printf("Distance Travelled : %.2f km\n",
                   distance);

            printf("Distance Covered   : %.2f km\n",
                   mission.status.distFromEarth);

            printf("Distance Remaining : %.2f km\n",
                   mission.status.distToDest);


            /*
               Calculate progress
            */

            float totalDistance;
            float progress;

            totalDistance =
                mission.status.distFromEarth +
                mission.status.distToDest;

            if (totalDistance > 0)
            {
                progress =
                    (mission.status.distFromEarth /
                     totalDistance) * 100.0;
            }
            else
            {
                progress = 100.0;
            }

            printf("Mission Progress   : %.2f%%\n",
                   progress);


            /*
               Progress bar
            */

            printf("Progress           : [");

            int bars = (int)(progress / 5);

            for (int i = 0; i < 20; i++)
            {
                if (i < bars)
                    printf("#");
                else
                    printf("-");
            }

            printf("]\n");


            /*
               Check destination reached
            */

            if (mission.status.distToDest <= 0)
            {
                mission.status.distToDest = 0;

                mission.missionCompleted = 1;

                printf("\n DESTINATION REACHED!\n");

                strcpy(mission.status.systemHealth,
                       "Mission Complete");

                writeLog("Destination Reached");
            }

            writeLog("Spacecraft Moved");
        }
    }


    /* ================= BACK ================= */

    else if (c == 6)
    {
        printf("\nReturning to main menu...\n");
    }

    else
    {
        printf("\n Invalid choice!\n");
    }

    pause_();
}
/* ---------------- 7. COMMUNICATION CENTER ---------------- */

void communicationCenter()
{
    if (!missionExists)
    {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

    printf("\n===== COMMUNICATION CENTER =====\n");
    printf("Signal Strength with Earth: %.2f %%\n",
           mission.signalStrength);

    /* Communication uses power */
    consumePower(1.5);

    if (strcmp(mission.weather, "Storm") == 0)
    {
        mission.signalStrength -= 40;

        if (mission.signalStrength < 0)
            mission.signalStrength = 0;

        printf(" Weather is bad! Signal degraded.\n");
    }

    if (mission.signalStrength <= 0)
    {
        printf(" SIGNAL LOST! Communication Failure. Mission Risk Increased.\n");

        strcpy(mission.status.systemHealth,
               "At Risk");

        writeLog("Communication Failure");
    }
    else
    {
        printf(" Communication link stable.\n");
    }

    printf("\nPower Remaining: %.2f %%\n",
           mission.status.power);

    pause_();
}

/* ---------------- 8. WEATHER MONITORING ---------------- */

void weatherMonitoring() {
    if (!missionExists) {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

    const char *conditions[] = {"Sunny", "Rain", "Storm", "Cloudy", "High Wind"};
    int idx = rand() % 5;
    strcpy(mission.weather, conditions[idx]);

    printf("\n===== WEATHER MONITORING =====\n");
    printf("Current Weather: %s\n", mission.weather);

    if (strcmp(mission.weather, "Storm") == 0) {
        printf("\n STORM DETECTED! Launch Cancelled / Mission at Risk.\n");
        mission.missionAborted = 1;
        writeLog("Launch Cancelled due to Storm");
    } else {
        printf("Conditions acceptable for mission operations.\n");
    }

    pause_();
}

/* ---------------- 9. EMERGENCY CONTROL ---------------- */

void emergencyControl() {
    if (!missionExists) {
        printf("\n No mission exists!\n");
        pause_();
        return;
    }

    const char *emergencies[] = {
        "Engine Failure", "Fuel Leak", "Solar Radiation",
        "Power Failure", "Communication Failure", "Oxygen Leak"
    };
    int idx = rand() % 6;

    printf("\n===== EMERGENCY ALERT =====\n");
    printf(" EMERGENCY: %s \n", emergencies[idx]);

    printf("\nChoose your response:\n");
    printf("1. Follow standard emergency protocol\n");
    printf("2. Ignore / risky improvisation\n");
    printf("Choice: ");
    int c;
    scanf("%d", &c);
    getchar();

    if (c == 1) {
        printf("\n Correct decision! Emergency handled. MISSION CONTINUES.\n");
        strcpy(mission.status.systemHealth, "Nominal");
        char logMsg[60];
        sprintf(logMsg, "Emergency Solved: %s", emergencies[idx]);
        writeLog(logMsg);
    } else {
        printf("\n Wrong decision! MISSION FAILED.\n");
        mission.missionAborted = 1;
        strcpy(mission.status.systemHealth, "Critical");
        writeLog("Mission Failed");
    }

    pause_();
}

/* ---------------- 10. MISSION LOG ---------------- */

void viewMissionLog() {
    FILE *fp = fopen("mission_log.txt", "r");
    if (fp == NULL) {
        printf("\n No log entries yet!\n");
        pause_();
        return;
    }

    printf("\n===== MISSION LOG =====\n");
    char line[200];
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    fclose(fp);
    pause_();
}

/* ---------------- 11. SAVE MISSION ---------------- */

void saveMission() {
    if (!missionExists) {
        printf("\n No mission to save!\n");
        pause_();
        return;
    }

    FILE *fp = fopen("mission.dat", "wb");
    if (fp == NULL) {
        printf("Error saving mission!\n");
        return;
    }
    fwrite(&mission, sizeof(struct Mission), 1, fp);
    fclose(fp);

    printf("\n Mission saved to mission.dat\n");
    writeLog("Mission Saved");
    pause_();
}

/* ---------------- 12. LOAD MISSION ---------------- */

void loadMission() {
    FILE *fp = fopen("mission.dat", "rb");
    if (fp == NULL) {
        printf("\n No saved mission found!\n");
        pause_();
        return;
    }
    fread(&mission, sizeof(struct Mission), 1, fp);
    fclose(fp);
    missionExists = 1;

    printf("\n Mission '%s' loaded successfully!\n", mission.missionName);
    writeLog("Mission Loaded");
    pause_();
}

/* ---------------- MAIN MENU ---------------- */

int main() {
    srand((unsigned int) time(NULL));
    int choice;

    while (1) {
        printf("\n===================================\n");
        printf("   SPACE MISSION CONTROL SIMULATOR\n");
        printf("===================================\n");
        printf("1.  Create New Mission\n");
        printf("2.  Launch Spacecraft\n");
        printf("3.  View Spacecraft Status\n");
        printf("4.  Crew Management\n");
        printf("5.  Fuel Management\n");
        printf("6.  Navigation System\n");
        printf("7.  Communication Center\n");
        printf("8.  Weather Monitoring\n");
        printf("9.  Emergency Control\n");
        printf("10. Mission Log\n");
        printf("11. Mission History\n");
        printf("12. Mission Progress\n");
        printf("13. Repair System\n");
        printf("14. Save Mission\n");
        printf("15. Load Mission\n");
        printf("16. Exit\n");

        if (scanf("%d", &choice) != 1) {
            // clear invalid input
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (choice) {
            case 1:  createMission(); break;
            case 2:  launchSpacecraft(); break;
            case 3:  viewStatus(); break;
            case 4:  crewManagement(); break;
            case 5:  fuelManagement(); break;
            case 6:  navigationSystem(); break;
            case 7:  communicationCenter(); break;
            case 8:  weatherMonitoring(); break;
            case 9:  emergencyControl(); break;
            case 10: viewMissionLog();break;
            case 11: missionHistory(); break;
            case 12: missionProgress();break;
            case 13: repairSystem();break;
            case 14: saveMission();break;
            case 15: loadMission();break;
            case 16: printf("\nExiting Mission Control. Goodbye!\n");
           exit(0);
        }
    }

    return 0;
}
