# ERPLAG-Compiler
This contains the code for a compiler of a new language ERPLAG. This is made as a part of a project for the course CSF363 Compiler Construction at Birla Institute of Technology and Science, Pilani.

## Guidelines for contribution
### Clone the repository to your local system
**Step 1:** Open terminal on your system and locate to the directory where you want the repository directory to be.
**Step 2:** After that run the following command to clone the repository into your system
````
git clone https://github.com/naman-luthra/ERPLAG-Compiler
````
**Step 3:** Locate to the repo directory using the following command 
````
cd ERPLAG-Compiler
````
**Step 4:** To open the project in vs code using the following commanf
````
code .
````
### Branches in the repository
- There are two global branches in our repository **main** and **develop**
- We will use the **main** branch for the tested and final version of the code
- **develop** will contain the code with complete features tested by the contributer

<img alt="Image showing the branching strategy" src="/assets/images/git-branching-strategy.png" width="500">

- For each feature/component contributer has to make a new branch taking develop as a base
- Furthermore for consistancy sake use - seperated lowecase names for branches
- Below is a basic flow of how to execute the same
  #### Making a new branch with develop as base
  - Change to the **develop** branch using 
    ```` 
    git checkout develop 
    ````
  - To create a new branch use 
    ```` 
    git checkout new-branch-name 
    ````
  - After this you can make the changes/additions required for the feature
  #### Commiting your changes and syncing with github
  - To add your changes to the staging area i.e. for them to be ready to be commited use
    ````
    git add .
    ````
  - To commit your changes use replacing "commit description" with a string containing the description of the changes in the commit
    ````
    git commit -m "commit description"
    ````
  - (One time step for each branch) To setup your branch in github and sync your changes
    ````
    git push --set-upstream origin branch-name
    ````
  - If you have already setup the branch and just want to sync use 
    ````
    git push
    ````
  #### Raising a pull request to merge your branch with develop
  - Navigate to the pull request section and click on the **New pull request** button
  - <img alt="Image showing step above" src="/assets/images/pull-request/step-1.png" width="500">
  - Use develop as the base branch and the branch you want to merge as the compare branch
  - <img alt="Image showing step above" src="/assets/images/pull-request/step-2.png" width="500">
  - Finally click on the **Create pull request** button to raise the pull request
  - <img alt="Image showing step above" src="/assets/images/pull-request/step-3.png" width="500">
  - Add the appropriate title and desciption to your pull request
  - <img alt="Image showing step above" src="/assets/images/pull-request/step-4.png" width="500">
  - After your PR has been reviewed it can be merged using the **Merge pull request** button
  - <img alt="Image showing step above" src="/assets/images/pull-request/step-5.png" width="500">
  - You can optionally delete the branch if you think it won't be of any use later
  - <img alt="Image showing step above" src="/assets/images/pull-request/step-6.png" width="500">