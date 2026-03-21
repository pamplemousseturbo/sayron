# sayron

sayron is a student monitoring and classroom management software designed to help educators maintain focus, improve engagement, and ensure a productive learning environment.

## overview

sayron provides real-time visibility into student activity on school-managed devices. it is intended for use by educational institutions to support teaching, reduce distractions, and promote responsible technology use in classrooms.

## features (for now)

- screenshot taking
- live screen monitoring  
- remote file explorer
- startup persistence
- remote screen control


## intended use

sayron is developed strictly for educational and administrative purposes. its primary goal is to assist teachers and school staff in guiding students during learning sessions.

this software is not designed for unauthorized surveillance or invasive monitoring outside of a legitimate academic context.

## ethical use notice

by using sayron, you agree to the following:

- you will only deploy the software in environments where you have explicit authorization (e.g., schools, institutions, or managed devices).  
- you will comply with all applicable privacy laws and regulations (such as gdpr, ferpa, etc.).  
- you will inform users (students, parents, or guardians where applicable) about monitoring practices when required.  

## disclaimer

this project is provided "as is", without warranty of any kind, express or implied.

the author and contributors:

- do not endorse or support any misuse of this software.  
- are not responsible for any damage, legal consequences, or misuse resulting from the deployment of sayron.  
- cannot be held liable for actions taken by users of this software.  

any use of sayron outside of its intended educational purpose is done entirely at your own risk.

## contribution

contributions are welcome. please ensure that any additions align with the ethical and educational goals of the project.

## build

the repository now includes a minimal qt widgets starter application built with cmake.

requirements:

- cmake 3.21+
- qt 5 or qt 6 with the widgets module installed
- a c++17-capable compiler

example:

```powershell
cmake -S . -B build
cmake --build build
```
