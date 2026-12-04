I made a simple linear neural net. Or whatever someone wishes to call it. 

Something that takes input data, runs calculations on it to guess as close as possible to a target number with the input data
and if it is wrong, it nudges the calculations a bit so it can get closer to the target number the next time around.


Then, after I looped it a few thousand times, 
I take the calculation numbers it ended up with in the final result and apply them as a formula against new, 
random numbers, and it gave me an approximation of their value.


Simple diagram of the concept at the start:

<img width="713" height="307" alt="image" src="https://github.com/user-attachments/assets/2c49d4c9-b5be-4d36-b7e5-b63a0cfc23cf" />



I hope to continue on this, and to learn more concepts. As I continue, the previous data stated here may not necessarily apply to the code
in the future, but can still be referenced as to how it started.
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
I updated the code from the simple linear regression net, and added the sigmoid function. 

<img width="935" height="449" alt="image" src="https://github.com/user-attachments/assets/8215f823-e244-4e25-9d25-56de3f8e7267" />

I will be working adding ReLu to replace the sigmoid functon. 
