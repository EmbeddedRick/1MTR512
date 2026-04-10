# Include Dependencies & Circular Reference Problem

## The Current Problem (BROKEN)

```
task_manager.h
    ↓ includes
tasks.h
    ↓ includes
task_manager.h  ← CIRCULAR! Can't compile
    ↑
    (back to start)
```

When the compiler processes:
```cpp
#include "task_manager.h"
```

It tries to include `tasks.h`, which tries to include `rocket.h`, which tries to include `task_manager.h` again — **infinite loop!**

Even with include guards (`#ifndef`), this causes problems because symbols aren't fully defined when needed.


## Fixed Include Chain (NO CIRCULAR DEPENDENCY)

```
common.h (base definitions)
    ↓
rocket.h (defines struct rocket_data)
    ↓
tasks.h (forward declares rocket_data, includes rocket.h)
    ↓
task_manager.h (forward declares needed types, NO includes tasks.h)
    
↓

main.cpp includes all three:
    #include "rocket.h"
    #include "tasks.h"
    #include "task_manager.h"
```

This is a **DAG** (Directed Acyclic Graph) — no cycles!

---

## The Pattern

```
GOOD - No circular dependency:
A.h → B.h → (nothing)
C.h → A.h, B.h

BAD - Circular:
A.h → B.h → A.h

FIX with forward declarations:
A.h → (forward declare B)
B.h → (forward declare A)
C.h → A.h, B.h
```

---

## What Gets Included Where

```
common.h
├─ Defines: state_e, MAX_STATES, etc.
└─ No includes needed

tasks.h
├─ Includes: rocket.h (needs struct rocket_data definition)
├─ Forward declares: Nothing needed
└─ Defines: Task function signatures, task handles

task_manager.h
├─ Forward declares: TaskHandle_t (or just use void*)
├─ Does NOT include: tasks.h
└─ Only includes: If absolutely necessary

main.cpp
├─ Includes: ALL of them in correct order
│   #include "rocket.h"      // Must come first
│   #include "tasks.h"       // Depends on rocket.h
│   #include "task_manager.h" // Lowest dependencies
└─ Now everything is available
```

---

## Why This Matters

**Before fix:**
```
$ compile
In file included from task_manager.h:5:
In file included from tasks.h:6:
In file included from rocket.h:7:
In file included from task_manager.h:5:
error: circular dependency detected
```

**After fix:**
```
$ compile
✓ No errors
✓ All symbols available
```
