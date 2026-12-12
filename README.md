# Arduino-project
I have created a study monitor that keeps track of temperature and the light in the room. For people who are curious about the data of how their room is while studying.

I have chosen tier 1.

I calculate the average temp, and the average light within a study session. It is useful to know if the room has good and comfortable conditions to study in.

How to run it :

Hardware needed
* Arduino Uno
* 16x2 LCD (pins 12, 11, 5, 4, 3, 2)
* DHT11 temperature sensor (pin 13)
* Photoresistor (A0)
* Push button (pin 8)

Arduino
1. Install the Arduino IDE.
2. Install the libraries DHT sensor library by Adafruit
4. Open arduino_project.ino, select your board and port under Tools, and upload.
5. Note your COM port and baude rate 9600.

Node-RED
1. Install Node-RED.
2. Install in Node-RED the node-red-dashboard and node-red-node-serialport.
3. Import the flow: flows(2).json.
4. Double-click the serial node and set the port to your COM port, baud rate to 9600, and split input on the newline character.
5  Deploy
6. Open the dashboard at http://localhost:1880/ui.

How to use
1. Press the button to start a session. The LCD shows the timer.
2. Live data will be displayed on the dashboard
3. Press the button again to stop the session.

Process & Reflection: My biggest issue with this project I would say is a lack of direction. I didn't really know what to do or where to start as I didn't have much of an idea at first of what to create. That combined with 
poor reading abilities left my project in my opinion. Subpar. I wouldn't necessarily say I solved this problem and more so that I just tried to work with it. If I were to do things differently I would have made sure to 
read the assignment better and to maybe take a lot more time brainstorming to create a better end product.

For sources and tool I used a lot of youtube more specifically watching a lot of science buddies to understand how to wire my arduino without starting a house fire. I did use a bit of ai for areas where I got stuck with 
node-red but in the end it all was less helpful in my opinion.
