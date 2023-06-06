 # linkedlistssimple-bell-kevin

linkedlistssimple-bell-kevin created by GitHub Classroom

Homework - Linked Lists Intro 
 
Brad Peterson – Weber State University 
 
Goal: To understand how to work with basic methods of a singly linked list. 

Assignment: Complete the .cpp file so that all tests succeed. Please read the instructions for these methods carefully.  I will be grading based 
on your ability to meet these requirements.    

For each of these methods, remember to draw out the algorithm on paper, and trace the process through an exact sequence of steps.  Also, it is 
highly effective to organize methods into sections of scenarios, going from the most specific to the most general.  The lecture videos give many 
hints and strategies. 
 
Complete the following methods for the singly linked list. 
 
• T getFifthElement() const.   This method returns the data at the fifth node of a linked list (the count starts at 1, not at 0).  It 
should throw an std::out_of_range if there is no fifth element. 
  
 
 
 
 
 
 
 
 
 
• void insertNewFifthElement(const T& value).  This method inserts a node containing value between the existing 4th and 5th 
nodes, so that the original 5th node becomes a 6th node.  If the collection has only 4 values, then insert it as a new last value.  If the 
collection has only 3 or fewer values, don’t insert.   
 
• void deleteFifthElement().  This method deletes the 5th node.  If there was a 6th node, the 4th node now points to the 6th node.  If 
there was no 6th node, the 4th node becomes the new back node.   
 
 
 
 
 
 
 
 
 
 
• void swapFifthAndSeventhElement().  This method rearranges the 5th and 7th nodes.  You are not allowed to swap the data in the 
nodes, you may instead only rearrange pointers.  No illustration is given here.  A straightforward start to solve this method  utilizes four 
temporary pointers, with one each pointing to the fourth, fifth, sixth, and seventh node.    
Note that because this class inherits from a base class, to access the data members, you need to always use this->.  Do not create those three 
data members again in the derived class.  (The detailed reason why is given here: https://isocpp.org/wiki/faq/templates#nondependent-name-
lookup-members). 





== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)
