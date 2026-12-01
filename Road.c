#include <stdio.h>
#include <string.h>

#define N 9
#define INF 999999
#define MAX_PATIENTS 5
#define MAX_CAP 10

char names[N] = {'E','A','B','C','D','F','G','H','J'};

int graph[N][N] = {
    {0,9,0,0,0,8,0,0,0},
    {9,0,5,4,0,0,0,0,0},
    {0,5,0,2,6,0,0,0,0},
    {0,4,2,0,3,7,0,0,0},
    {0,0,6,3,0,0,4,5,7},
    {8,0,0,7,0,0,3,0,0},
    {0,0,0,0,4,3,0,0,0},
    {0,0,0,0,5,0,0,0,0},
    {0,0,0,0,7,0,0,0,0}
};

typedef struct {
    int general;
    int icu;
    int oxygen;
    int ventilators;
    int doctors;
} Resources;

typedef struct {
    char level;
    int priority;
    Resources need;
} Patient;

typedef struct {
    char name;
    Resources available;
} Hospital;

Hospital hospitals[2] = {
    {'H', {4,2,8,2,8}},
    {'J', {3,3,10,3,10}}
};

Patient patients[MAX_PATIENTS];

int memo[MAX_PATIENTS+1]
        [MAX_CAP+1][MAX_CAP+1]
        [MAX_CAP+1][MAX_CAP+1][MAX_CAP+1];

int selected[MAX_PATIENTS];

/* Convert location character into graph index */
int findLocation(char location) {
    for(int i = 0; i < N; i++) {
        if(names[i] == location)
            return i;
    }
    return -1;
}

/* Dijkstra's shortest path algorithm */
void dijkstra(int source, int dist[], int parent[]) {
    int visited[N] = {0};

    for(int i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[source] = 0;

    for(int count = 0; count < N-1; count++) {
        int u = -1;
        int min = INF;

        for(int i = 0; i < N; i++) {
            if(!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        if(u == -1)
            break;

        visited[u] = 1;

        for(int v = 0; v < N; v++) {
            if(!visited[v] && graph[u][v] > 0 &&
               dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }
}

/* Display shortest route */
void displayRoute( int destination, int parent[]) {
    int path[N];
    int count = 0;
    int current = destination;

    while(current != -1) {
        path[count++] = current;
        current = parent[current];
    }

    printf("\nShortest Route: ");

    for(int i = count-1; i >= 0; i--) {
        printf("%c", names[path[i]]);

        if(i > 0)
            printf(" -> ");
    }

    printf("\n");
}

/* Assign resource requirements based on emergency category */
Patient createPatient(char level) {
    Patient p;
    p.level = level;

    if(level == 'N') {
        p.priority = 10;
        p.need = (Resources){1,0,1,0,1};
    }
    else if(level == 'M') {
        p.priority = 20;
        p.need = (Resources){0,1,2,0,2};
    }
    else {
        p.priority = 30;
        p.need = (Resources){0,1,3,1,3};
    }

    return p;
}

/* Check whether a hospital can support a patient */
int canTreat(Resources r, Patient p) {
    return r.general >= p.need.general &&
           r.icu >= p.need.icu &&
           r.oxygen >= p.need.oxygen &&
           r.ventilators >= p.need.ventilators &&
           r.doctors >= p.need.doctors;
}

/* Reserve resources for the incoming emergency */
Resources reserveResources(Resources r, Patient p) {
    r.general -= p.need.general;
    r.icu -= p.need.icu;
    r.oxygen -= p.need.oxygen;
    r.ventilators -= p.need.ventilators;
    r.doctors -= p.need.doctors;

    return r;
}

/* 0/1 Multidimensional Knapsack DP */
int optimizeResources(int index, int g, int ic,
                      int o, int v, int d, int n) {

    if(index == n)
        return 0;

    int *ans = &memo[index][g][ic][o][v][d];

    if(*ans != -1)
        return *ans;

    /* Option 1: Do not allocate resources to this patient */
    int best = optimizeResources(index+1,g,ic,o,v,d,n);

    /* Option 2: Allocate resources to this patient */
    Patient p = patients[index];

    if(p.need.general <= g &&
       p.need.icu <= ic &&
       p.need.oxygen <= o &&
       p.need.ventilators <= v &&
       p.need.doctors <= d) {

        int take = p.priority +
            optimizeResources(
                index+1,
                g-p.need.general,
                ic-p.need.icu,
                o-p.need.oxygen,
                v-p.need.ventilators,
                d-p.need.doctors,
                n
            );

        if(take > best)
            best = take;
    }

    *ans = best;
    return best;
}

/* Reconstruct the patients selected by DP */
void reconstruct(int n, Resources r) {
    int g = r.general;
    int ic = r.icu;
    int o = r.oxygen;
    int v = r.ventilators;
    int d = r.doctors;

    for(int i = 0; i < n; i++) {
        int skip = optimizeResources(i+1,g,ic,o,v,d,n);

        if(patients[i].need.general <= g &&
           patients[i].need.icu <= ic &&
           patients[i].need.oxygen <= o &&
           patients[i].need.ventilators <= v &&
           patients[i].need.doctors <= d) {

            int take = patients[i].priority +
                optimizeResources(
                    i+1,
                    g-patients[i].need.general,
                    ic-patients[i].need.icu,
                    o-patients[i].need.oxygen,
                    v-patients[i].need.ventilators,
                    d-patients[i].need.doctors,
                    n
                );

            if(take > skip) {
                selected[i] = 1;
                g -= patients[i].need.general;
                ic -= patients[i].need.icu;
                o -= patients[i].need.oxygen;
                v -= patients[i].need.ventilators;
                d -= patients[i].need.doctors;
            }
        }
    }
}

/* Display hospital resources */
void displayResources(Resources r) {
    printf("\nGeneral Beds : %d", r.general);
    printf("\nICU Beds     : %d", r.icu);
    printf("\nOxygen Units : %d", r.oxygen);
    printf("\nVentilators  : %d", r.ventilators);
    printf("\nDoctors      : %d\n", r.doctors);
}

int main() {
    char location, level;
    int source, dist[N], parent[N];
    int choice, hospitalIndex = -1;

    printf("============================================\n");
    printf(" EMERGENCY RESPONSE & HOSPITAL RESOURCE SYSTEM\n");
    printf("============================================\n");

    printf("\nAvailable Locations: E A B C D F G H J");
    printf("\nEnter current emergency location: ");
    scanf(" %c", &location);

    source = findLocation(location);

    if(source == -1) {
        printf("\nInvalid location!\n");
        return 1;
    }

    printf("\nEmergency Levels:");
    printf("\nN - Normal");
    printf("\nM - Moderate");
    printf("\nC - Critical");

    printf("\nEnter emergency level: ");
    scanf(" %c", &level);

    if(level != 'N' && level != 'M' && level != 'C') {
        printf("\nInvalid emergency level!\n");
        return 1;
    }

    Patient emergency = createPatient(level);

    printf("\n1. Select hospital manually");
    printf("\n2. Find nearest suitable hospital");
    printf("\nEnter choice: ");
    scanf("%d", &choice);

    if(choice != 1 && choice != 2) {
        printf("\nInvalid choice!\n");
        return 1;
    }

    dijkstra(source,dist,parent);

    /* Hospital selection */
    if(choice == 1) {
        char hospitalChoice;

        printf("\nAvailable Hospitals: H and J");
        printf("\nSelect hospital: ");
        scanf(" %c", &hospitalChoice);

        if(hospitalChoice == 'H')
            hospitalIndex = 0;
        else if(hospitalChoice == 'J')
            hospitalIndex = 1;
        else {
            printf("\nInvalid hospital!\n");
            return 1;
        }

        if(!canTreat(hospitals[hospitalIndex].available,emergency)) {
            printf("\nHospital does not have sufficient resources!\n");
            return 0;
        }
    }
    else {
        int minimumDistance = INF;

        for(int i = 0; i < 2; i++) {
            int index = findLocation(hospitals[i].name);

            if(dist[index] != INF &&
               dist[index] < minimumDistance &&
               canTreat(hospitals[i].available,emergency)) {

                minimumDistance = dist[index];
                hospitalIndex = i;
            }
        }

        if(hospitalIndex == -1) {
            printf("\nNo suitable hospital is available!\n");
            return 0;
        }

        printf("\nGreedy Algorithm selected nearest eligible hospital: %c\n",
               hospitals[hospitalIndex].name);
    }

    int destination = findLocation(hospitals[hospitalIndex].name);

    if(dist[destination] == INF) {
        printf("\nHospital is unreachable!\n");
        return 0;
    }

    printf("\n========== EMERGENCY ROUTE ==========\n");

    displayRoute(destination,parent);

    printf("Shortest Travel Distance/Time Cost: %d units\n",
           dist[destination]);

    /* Reserve resources for incoming emergency */
    Resources remaining =
        reserveResources(hospitals[hospitalIndex].available,emergency);

    printf("\n========== HOSPITAL DETAILS ==========\n");
    printf("Selected Hospital: %c\n",
           hospitals[hospitalIndex].name);

    printf("Incoming Emergency: %s\n",
           level == 'N' ? "Normal" :
           level == 'M' ? "Moderate" : "Critical");

    printf("\nResources after incoming emergency:\n");
    displayResources(remaining);

    /* Input additional waiting patients */
    int n;

    printf("\nEnter number of additional waiting patients (0-5): ");
    scanf("%d",&n);

    if(n < 0 || n > MAX_PATIENTS) {
        printf("\nInvalid number of patients!\n");
        return 1;
    }

    for(int i = 0; i < n; i++) {
        char patientLevel;

        printf("\nEnter level for waiting patient %d (N/M/C): ",i+1);
        scanf(" %c",&patientLevel);

        if(patientLevel != 'N' &&
           patientLevel != 'M' &&
           patientLevel != 'C') {
            printf("\nInvalid emergency level!\n");
            return 1;
        }

        patients[i] = createPatient(patientLevel);
    }

    /* Initialize DP memoization table */
    memset(memo,-1,sizeof(memo));
    memset(selected,0,sizeof(selected));

    printf("\n========== DYNAMIC PROGRAMMING ==========\n");

    int maximumPriority = optimizeResources(
        0,
        remaining.general,
        remaining.icu,
        remaining.oxygen,
        remaining.ventilators,
        remaining.doctors,
        n
    );

    reconstruct(n,remaining);

    printf("\nMaximum Allocated Priority Score: %d\n",
           maximumPriority);

    printf("\nPatients selected for resource allocation:\n");

    int allocated = 0;

    for(int i = 0; i < n; i++) {
        if(selected[i]) {
            allocated++;

            printf("Patient %d - %s (Priority: %d)\n",
                   i+1,
                   patients[i].level == 'N' ? "Normal" :
                   patients[i].level == 'M' ? "Moderate" : "Critical",
                   patients[i].priority);
        }
    }

    if(allocated == 0)
        printf("No additional patients could be allocated resources.\n");

    /* Calculate remaining resources */
    for(int i = 0; i < n; i++) {
        if(selected[i]) {
            remaining.general -= patients[i].need.general;
            remaining.icu -= patients[i].need.icu;
            remaining.oxygen -= patients[i].need.oxygen;
            remaining.ventilators -= patients[i].need.ventilators;
            remaining.doctors -= patients[i].need.doctors;
        }
    }

    printf("\n========== FINAL RESOURCE STATUS ==========\n");
    displayResources(remaining);

    printf("\n========== PROJECT SUMMARY ==========\n");
    printf("Incoming emergency resources reserved successfully.\n");
    printf("Hospital: %c\n",hospitals[hospitalIndex].name);
    printf("Additional patients allocated: %d/%d\n",allocated,n);
    printf("Algorithms Used: Dijkstra, Greedy and Dynamic Programming\n");

    printf("\nSystem execution completed.\n");

    return 0;
}
