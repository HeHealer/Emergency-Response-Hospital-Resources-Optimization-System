=====================================================================
 EMERGENCY RESPONSE & HOSPITAL RESOURCE ALLOCATION SYSTEM
=====================================================================
 Course   : Design & Analysis of Algorithms (DAA) - Project Based Learning
 Program  : B.Tech CSE (AI/ML)
 Student  : Avishi Singhal
 Roll No  : 590022192
 Batch    : 15
=====================================================================


1. OVERVIEW
-----------
A console-based decision-support system for medical emergencies. Given
an emergency location and the severity of the patient's condition, it:

  1. Finds the shortest route to a hospital          (Dijkstra)
  2. Chooses the nearest hospital that can treat     (Greedy)
     the patient
  3. Shares the hospital's leftover resources among  (Dynamic Programming)
     waiting patients to maximise total priority      0/1 knapsack


2. PROBLEM STATEMENT
--------------------
During a medical emergency:
  - Which hospital should the patient go to?
  - How do we reach it fastest?
  - How do we share limited hospital resources (beds, ICU, oxygen,
    ventilators, doctors) among the waiting patients?


3. ALGORITHMS USED
------------------
a) Dijkstra's Algorithm
   - Runs from the emergency location over the city graph
     (9 nodes, weighted roads).
   - Gives the shortest travel cost to every location and the route.
   - Time complexity: O(V^2) = O(81)

b) Greedy Algorithm
   - Between hospitals H and J, picks the nearest one that has enough
     resources for the incoming patient (checked by canTreat()).
   - Time complexity: O(H), approx. O(1) for 2 hospitals

c) Dynamic Programming (0/1 multi-dimensional knapsack)
   - Each waiting patient is an item:
       value  = priority score
       weight = 5 resource types
       capacity = hospital's leftover resources
   - Each patient is taken fully or not at all.
   - Recurrence:
       f(i, g, ic, o, v, d) = max( f(i+1, g, ic, o, v, d),
                                   priority[i] + f(i+1, g-need...) )
       Base: f(n, ...) = 0
   - Implemented by optimizeResources() with memoization, plus a
     reconstruction step to recover the chosen patients.
   - Time complexity: O(n x G x I x O x V x D)
     (small in practice: n <= 5 and every capacity <= 10)


4. CITY GRAPH (9 LOCATIONS)
---------------------------
Locations: E (emergency), A, B, C, D, F, G, H (hospital), J (hospital)

Roads (undirected) and costs:
  E-A = 9     C-D = 3
  E-F = 8     C-F = 7
  A-B = 5     F-G = 3
  A-C = 4     G-D = 4
  B-C = 2     D-H = 5
  B-D = 6     D-J = 7

Example: E -> Hospital H
  Shortest route : E -> F -> G -> D -> H
  Cost           : 8 + 3 + 4 + 5 = 20 units
  Alternatives   : E-A-C-D-H = 21,  E-F-C-D-H = 23


5. RESOURCE MODEL
-----------------
Priority score: Normal = 10 | Moderate = 20 | Critical = 30

  Level      Priority  Bed  ICU  O2  Vent  Doctor
  ---------  --------  ---  ---  --  ----  ------
  Normal        10      1    0    1    0      1
  Moderate      20      0    1    2    0      2
  Critical      30      0    1    3    1      3

Initial hospital capacity:

  Resource        Hospital H   Hospital J
  --------------  ----------   ----------
  General beds         4            3
  ICU beds             2            3
  Oxygen units         8           10
  Ventilators          2            3
  Doctors              8           10


6. PROGRAM FLOW
---------------
  1. Start
  2. Input emergency location, emergency level (N/M/C) and mode
       Mode 1 = select hospital manually
       Mode 2 = find nearest suitable hospital (Greedy)
  3. Validate input (invalid -> print error and end)
  4. Create the patient (resource need + priority)
  5. Run Dijkstra from the source location
  6. Select hospital (manual: H or J / greedy: nearest that canTreat())
  7. If hospital cannot treat the patient -> insufficient resources, end
  8. Show route and cost; reserve resources for the incoming patient
  9. Input n (0-5) waiting patients and their levels
 10. Run DP knapsack (optimizeResources + reconstruction)
 11. Display selected patients and final resource status
 12. End


7. INPUTS
---------
  Emergency location : one of  E A B C D F G H J
  Emergency level    : N (Normal), M (Moderate), C (Critical)
  Mode               : 1 (manual hospital) or 2 (nearest suitable)
  Waiting patients   : integer 0 to 5, then a level (N/M/C) for each


8. SAMPLE RUN
-------------
  Emergency location      : E
  Emergency level         : C
  Mode                    : 2
  Waiting patients        : 2  (Patient 1 = N, Patient 2 = M)

  Output:
    Greedy selected hospital : H
    Shortest route           : E -> F -> G -> D -> H
    Shortest travel cost     : 20 units

    Resources of H after the incoming Critical patient:
      General beds 4, ICU 1, Oxygen 5, Ventilators 1, Doctors 5

    DP maximum allocated priority score : 30
    Patients selected : Patient 1 - Normal (10)
                        Patient 2 - Moderate (20)

    Final resource status:
      General beds 3, ICU 0, Oxygen 2, Ventilators 1
      (Doctors = 2, by calculation)

    Project summary:
      Hospital: H | Additional patients allocated: 2/2
      Algorithms: Dijkstra, Greedy and Dynamic Programming


9. HOW TO RUN
-------------
NOTE: The presentation does not state the programming language or the
source file name. The steps below assume C++; change the file name or
commands to match your actual source code.

  Compile : g++ -o emergency_system main.cpp
  Run     : ./emergency_system        (Linux / macOS)
            emergency_system.exe      (Windows)

Then follow the on-screen prompts (location, level, mode, waiting
patients).


10. LIMITATIONS
---------------
  - City graph, hospitals and capacities are fixed in the program.
  - Travel cost is a static road weight (no live traffic).
  - Only two hospitals; greedy rule uses distance and feasibility only.
  - DP supports at most 5 waiting patients and small capacities.


11. FUTURE SCOPE
----------------
  - Load graph and hospital data from files or a map service.
  - Support more hospitals and real-time traffic.
  - Add a graphical interface that draws the route on a map.


12. FILES
---------
  Emergency_Response_DAA_PBL.pptx  - project presentation
  Project report                   - detailed written report
  readme.txt                       - this file


=====================================================================
 Conclusion: Dijkstra gives the fastest route, Greedy picks the
 nearest capable hospital, and DP allocates scarce resources to
 maximise patient priority. Together they form a practical
 emergency decision-support system.
=====================================================================