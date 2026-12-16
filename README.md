# The Problem
The scenario was the academic advisors within the Computer Science department requested an interactive application to display an alphanumerically-sorted listed of courses with functionality to search and print a specific course's information.\

# The Approach
I first developed algorithm pseudocode to approach the application using three different data structures--vector, hash table, and a binary search tree.\
Then, I conducted an analysis of the runtime and memory required for each algorithm to explore the benefits and trade-offs of each structure.\
The analysis helped inform my final data structure recommendation for use in the application, which was the vector structure.\
My primary reasoning was the lowest runtime complexity of the three structure's algorithms.\

# Overcoming Roadblocks
Initially, I had not accounted for the runtime of helper functions such as the prerequisite validation and tree insertions within the algorithms.\
Feedback from my professor was helpful in pointing this out after submitting my Project One document.\
To aid in my learning, I revisited my analysis document and revised the analyses, benefits & trade-offs section, and my final recommendation reasoning based on the updated runtime complexities.\

# Growth In Software Design and Development
After completing these projects and my course, I understand there's deeper complexity to choosing the right structure to hold data than just what appears to be the right choice for the data and use case.\
Prior, I would think more simply put that this data has this relation and would be used in this way, so this seems like a logical way of inputting the data.\
Now, I can take into account the fact that different structures will require vastly different computations to accomplish the inputting of data, handling of it, and outputting it.\
That can exponentially effect the runtime and memory usage of the algorithms that could affect user experiences dramatically.\

# Maintainability, Readability, and Adaptability
Through this course specifically, I was exposed to a more clearly structured way of outlining sections of the code through in-line comments, and section headers using the comments from provided sample code to begin assignments.\
I took a liking to the organization of it, and I decided to incorporate a similar structure into my project's code to practice ease of maintenance.\
To help with readability, I followed best practices of naming variables in plain English and using camelCase naming conventions.\
I believe the code could be adapted relatively well with the incorporation of modular helper functions, such as public helper functions setFileName & openFile, and the global helper function isValidFileName.\
