---
title: "Laboratory task 4: synchronization (Splitting the toy trains)"
bookHidden: true
---

## Task

Santa has outsourced the toy train manufacturing. Unfortunately, the delivered trains turned out to be too long and with random carriage colors, but Santa can only deliver smaller trains, and has to make sure the carriage colours make sense. Help the elves to split the long trains.

Well, at least the toy train is an MU train, so there is no distinction between a locomotive and a regular carriage.

./workshop N M K

## Graded stages

1. Implement a single elf thread. Santa provides this elf with randomly generated data of size N, where each byte corresponds to the colour of a single carriage (so the whole buffer represents a very long toy train, there are 10 colours in total), and a dynamically allocated string of a random size in range <M, 2*M>, representing the desired sequence of carriages. Elf goes through the long train and searches for the desired sequence. Once encountered, the elf takes the matching carriages out of the oversized train and increments the counter by one. Once the elf reaches the end of the train, it finishes the work and reports the number of matching trains to Santa. Santa prints the number of matches.
2. Create NUM_ELVES threads, each receives a different long train, but the same pattern to search for.
The number of seats is the workshop is limited, so after the last visit from a labour inspector, Santa can’t allow all of the elves to work at the same time. Limit the number of elves that split the toy trains by the number of seats K, other elves must sleep and only start once a seat is freed up.
Once an elf starts splitting, print “Elf <number> started work”, and once the elf reaches the end of the train, print “Elf <number> has reached the end of the train with <number of matches>”.
Santa prints the total of all trains at the end.
3. To keep track of the current micro-trends, Santa has appointed a supervisor elf that reports a fashionable colour sequence (generated randomly in the same way as in the stage 1) to other elves. To keep the critical section short, it first generates the new sequence and only then substitutes the pointer under a lock. Elves must not block each other, so RW-lock must be used. Elves retake the read lock each time they finish the sequence of reach the end of the train.
A new sequence is generated every 500ms. It is also announced via printf.
4. Since the desired sequence can now change, it makes sense to go through the leftover long train again. Between such iterations, each elf releases its seat and goes to sleep for 100ms. But elves mustn't waste time, so now each can only wait for a seat for 10ms, and if unsuccessful, finishes work for good, even if nothing was done. The main thread waits for any user input (e.g. via scanf), then tries to makes sure the elves finish before starting a new pass through the train (hint: you can use semaphore from stage 2 for this and just take all the seats out of the workshop). Make sure you properly take out the matching carriages out of the train. It can be that at some point there will be no new matches.
