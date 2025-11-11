# coc-project-bank-simulator


###  The Problem We're Solving

the customers are fed up. They're spending too much time staring at the ceiling and tapping their feet in the lobby. The bank manager is hearing the complaints and needs to know one thing: **Do we have to hire another person?** Hiring is expensive, so we can't just guess.

This C program is our 8-hour shift, data-crunching hero. It runs a full day of banking in a few seconds, modeling every customer arrival, every transaction, and every miserable minute spent waiting in line, so we can give the manager **proof**, not hunches.

---

###  How the Program Works:

Think of our program as a tiny, digital branch manager:

* **The Clock:** A single `for` loop ticks 480 times, covering every minute of the 8-hour day.
* **The Front Door (Arrivals):** We use the **Poisson distribution** (a fancy math concept) to realistically decide if 0, 1, or 2 customers show up each minute. We ask the user for the typical traffic rate ($\lambda$).
* **The Line (The Queue):** Instead of a messy array, we use a **Linked List**—it's like a chain of `Customer` structs connected by **pointers**—to perfectly model a real line where people are added to the back and served from the front. We use `malloc` and `free` to make sure we're not wasting digital space!
* **The Teller:** We track when the single teller is busy (`teller_free_time`). When they're done, they grab the next person from the front of the queue and record their total **wait time**.



Final analysis includes:
 **Mean (Average)**  "If you came to our bank 100 times, this is how long you'd wait on average." | Is the **system fundamentally broken?** (If the Mean is high, YES.) 
**Median** "Half of our customers waited less than this time." | Is the experience **fair**? (It ignores those one or two massive, one-off waits.)
**Mode** "This is the most common wait time. We are most likely to serve you in this many minutes." | Where does the **bottleneck time** cluster? 
**Standard Deviation** "How *crazy* is the wait? Is it always consistent, or totally random?" | A **high $\sigma$** means an unpredictable, frustrating experience. 
**Longest Wait** "The worst experience any customer had today." | This is the source of the **most painful complaints**. We must fix this specific outlier. 


###  To Run the code

You'll need a standard C compiler (like GCC) and the math library.

1.  **Compile with Math:** `gcc poisson.c -o poisson -lm`
2.  **Run:** `./poisson`
