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
<br>
<br>


I made this a multi layer perceptron, and implemnted ReLu alongside the Sigmoid function.

<img width="886" height="452" alt="image" src="https://github.com/user-attachments/assets/9b009c73-0d73-4276-be96-e3d4f15b1a46" />

What I did learn was that the ReLu function here is necessary in order to keep the same
error strength in order for the machine to keep learning.

The Sigmoid, contrary to what I expected, is still kept for the calculation of probability. 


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
<br>
<br>


I added a second set of data to the loop, and as I did painfully notice - the copy n paste work, then changing old variables to new, making sure all variables are there etc, was a pain. So I did add functions to it as well. Was a nice little ''function'' to tidy up the code as well. More readable. Alongside the need to add a function for the math, I had noticed the need to implement biases as my calculations kept flatlining in the tug and pull between the different datasets. 

<img width="896" height="471" alt="image" src="https://github.com/user-attachments/assets/f312342d-6b21-4860-9de8-d95993bd851d" />

<br>
<br>
<br>
<br>
<br>
<br>

I added a vector. Nothing major, but does open/bridge to the realm of OOP here.

<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>

I added a class, and the XOR problem. Solves the XOR problem with around 99.9% accuracy. 
I want to try and simulate the visuals for this in the future. 

<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>

I added a multi-class function.
<img width="822" height="423" alt="image" src="https://github.com/user-attachments/assets/44405c70-3225-42e5-a7aa-4fa03572feff" />


<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>

I implemented medical diagnoses capabilities - a simple healthy or infected scale - to the learning curve. 
Takes input of fever count, heart rate, and blood cell count, then presents the probability of it either being an infection or healthy. 
Takes answers within the scope of 0-1. For example, 0.0047 or 0.5. 
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>
<br>

I implemented a 1D-vector refactor to change the way variables are stored, and used. 

Test.



