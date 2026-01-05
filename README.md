# Process Scheduler Using 2-3-4 Trees

## Overview

This project implements a simplified **process scheduler** inspired by the Linux **Completely Fair Scheduler (CFS)**. The goal is to simulate fair CPU scheduling by managing active processes in a balanced search tree structure, ensuring that all processes receive an equitable chance to execute.

Instead of using a red-black tree directly (as done in the Linux kernel), this implementation uses a **2-3-4 tree**, relying on the well-known **isomorphism between red-black trees and 2-3-4 trees**. This choice simplifies the implementation while preserving the same balancing properties and asymptotic performance.

---

## Problem Description

Modern operating systems allow many processes to run concurrently, while only a limited number of CPU cores are available for execution. Because of this, processes must compete for CPU time. A **process scheduler** is responsible for deciding which process runs at any given moment and for how long.

In this project, the scheduler:

* Maintains a set of active processes in a waiting queue
* Selects processes fairly based on their waiting time
* Periodically preempts running processes and reinserts them into the queue if they are not finished

---

## Process Model

Each process is defined by the following attributes:

* **Process name** (string, up to 256 characters)
* **Time to complete** – total CPU time required for the process to finish
* **Maximum waiting time** – upper bound on how long a process may wait before being rescheduled
* **Current waiting time** (initially 0)
* **Current execution time** (initially 0)

Processes are ordered in the scheduling structure by their **current waiting time**.

---

## Scheduling Algorithm

The scheduling procedure works as follows:

1. The process with the **smallest waiting time** (leftmost node in the tree) is selected and removed from the tree.
2. The selected process executes for one **time slice**, or until it finishes if less time is required.
3. The execution time and waiting time of the selected process are updated.
4. The waiting time of **all remaining processes** in the tree is increased.
5. If a process reaches or exceeds its maximum waiting time, its waiting time is reduced and the process is reinserted into the tree.
6. If the selected process has not finished execution, it is reinserted into the tree at the appropriate position.
7. The algorithm repeats until no active processes remain.

This approach ensures fairness while maintaining efficient operations.

---

## Data Structure Choice

The waiting queue is implemented using a **2-3-4 tree**, which provides:

* Guaranteed logarithmic time complexity for insertion, deletion, and search
* Balanced structure at all times
* A direct theoretical correspondence with red-black trees

Using a 2-3-4 tree simplifies reasoning about node splits and merges while remaining faithful to the behavior of red-black trees used in real-world schedulers.

---

## What Was Implemented

* A full implementation of a **2-3-4 tree**
* A process abstraction with all required timing parameters
* A scheduler that simulates fair CPU scheduling
* Logic for time slicing, preemption, and reinsertion of processes
* Ordering of processes based on waiting time

---

## Educational Value

This project demonstrates:

* How operating systems schedule competing processes
* Practical usage of balanced search trees
* The isomorphism between red-black trees and 2-3-4 trees
* Fair scheduling strategies inspired by real-world OS kernels

---

## Notes

This is a **simulation**, not a real kernel-level scheduler, but it closely follows the core ideas behind Linux's Completely Fair Scheduler.
