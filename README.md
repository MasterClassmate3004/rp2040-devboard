This is a custom-developed DevBoard made using the https://blueprint.hackclub.com/starter-projects/devboard guide as a reference.
I would like to thank Kai Pereira for this amazing guide that teaches in detail on how to make a devboard ourselves.


I created this Development Board because I wanted to take up a challenging hardware project after last three months of getting to the flow of creating hardware projects. 
Additionally the INA219 sensor novelty was added as it would help me for one of my personal projects as well.

The main controller is the RP2040 which is also present in the Raspberry Pi Pico board. 
A USB-C connector is included for connections.
3.3V regulator
12 MHz quartz crystal
External flash memory
GPIO headers
BOOT button
SWD header
INA219 and shunt resistor

The schematics is as follows:
<hr>
<img width="849" height="595" alt="image" src="https://github.com/user-attachments/assets/98051ab4-4880-427f-96ea-29fc6f0eba1a" />
<hr>
The schematics includes all connections on the Devboard with each separate part being grouped. Additional decoupling capacitors are also added for each GPIO pin in the board as well.

<br>
<br>

The routing is as follows:
<hr>
<img width="287" height="557" alt="image" src="https://github.com/user-attachments/assets/c5ca0f07-24a0-4a80-bac9-e82e9febb5a2" />
<hr>

The routing is essentially the most tedious part of the project. Keeping in mind the differential pair and the fast data lines, there are some constraints that need to be taken 
care of in the routing.

<br>
<br>

For the firmware the code initialises serial connection and configures GPIO 20 and 21 for I2C.
Then it tries to find INA219 and 0x40 and reads the monitored voltage across the shunt resistor.   
Then it calculates the current and prints the readings. 

<hr>
