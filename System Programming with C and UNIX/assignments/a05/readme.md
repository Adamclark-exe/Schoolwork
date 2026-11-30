(CLIENT)
VALIDATE Command Line arguments for message length, Port Number and Prefix, as well as wether or not the message is comprised of ASCII Characters
ASSIGN PORT TO CLIENT
SEND message to server via port argument
on recv print message

(SERVER)
INITIALIZE Server
VALIDATE Command Line arguments for Port Number and Prefix, as well as wether or not the Prefix is comprised of ASCII Characters
ASSIGN PORT TO SERVER RESPONSE
SEND reply to client via port argument
print send message