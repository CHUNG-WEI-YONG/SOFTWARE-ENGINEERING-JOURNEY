## This is my journey in learning a project app
I use to learn qt project and also http request

## DAY1
I build up a qt project with ui in login dialog

## DAY 2
adding a signin dialog with signal button connected.
I connect a button "Sign In " with signal connected from clicked button to a the function call in signin dialog , then the signin dialog fnction send a signal to mainwindow which call a function that change the window shown

## DAY 3
adding a basic style and error message to the sign in page and also adding verification of email address

## DAY4
adding a http request manager for sign in pae by using signal and slots with jsonobject , this help to build up the email verify function

## DAY5
Building up a Logic system that helps to register for post and get method link , then handle post and get 
The handle get function help to search at _get_handles based on the requested string and also pass in the function inside the _get_handles

## DAY6 
Using config.ini to set up the port for both gateserver and qtui with class config to manage the port and ip address to make the code easier to be read

## DAY 7
Adding a new VarifyServer by using nodejs and javascipt to send email to verification to the user entered email 
in qtui so by now three server with qtui accept email and send rquest to gateserver port then the gateserver initialise 
a server class with logic system to handdle the post request then send it to varifyserver with what message.proto set up then the varifyserver continue 
to read and send the email to the sign in email

## DAY 8
Using a connection pool to manage httpconnection class and also grpc connection to handle the high concurrency request to allow gateserver and webserver to handle more request at the same time 
and also using a thread pool to manage the thread for each connection to avoid blocking the main thread

## DAY 9
Adding the small function for user to see the password when entering in line edit for password and confirm password by changing the state with qss file design

## DAY 10
By using a timer in the sign in dialog in qt , after successfully sign in the account , user will directed to a page showing sign in successful and return to log in page in 5 s,
this using the slot and signal function in qt.

## DAY 11 
Adding ui page for reset password function and adding a new route at LogicSystem to manage the logic then a new function in class MysqlDao and Mysqlmgr to reset the password

## DAY 12
Adding logic in log in ui of qtui to allow user login function that send a Httphandlepost to gateserver , the function of handle user_login in logicsystem done , mgr and dao of sql is
added with a checkpassword function and return the query of userinfo with name,token and id.

## DAY 13 
Adding the StatusServer that handle the connection pool with struct server that record port and ip and the connection count , it return the least connection count to the gateServer while recording the id and token

## DAY 14
Writing the tcp connection handle at ChatServer that use four functions , readhead,readlen,readbody,and readall, readlen is the function which read all the required length of byte then use the lambda function pass in to processs the data.
Readhead call readall for the first four byte and get the id and length then call readbody,readbody read the next body and if not until the length it will continue reading. After reading all , it will save in a class Csession ,  a Csession is a class that manage by server for each user , it save , send and receive user data

## DAY 15
Adding login logic in the gateserver that allow it to return the userinfo to the frontend qtui , then also add on tcpmanager at qtui to manage the tcp connection with the chatserver.

## WHOLE PROCESS UNTIL NOW
The qtui send a login to the gateserver , then gateserver use sql to find the record of the user , if has , then gateserver use grpc to call getChatServer at the statusServer , statusServer get and save the id and generate a token then save the id and token in an unordered map , then the statusServer return it to gateserver through grpc , then gateserver use http to send to qtui. Qtui used the info return to connect to the server and return success when connected , but without changing page.

## DAY 16
Write for the qt ui frontend for the chatserver , the ui has three parts .with tool widget , chat user widget with a small component widget for each user info , then use a qml file to do for the desgin of user chatpage.

## DAY 17 
Complete the ui part for the exist of the chat history in the bubble structure with green for user and white for the sender

## DAY 18
Adding function for search bar in the qtui by using a ListWidget and a class SearchItem based from a ListItem class , the ListItem is suitable for all the item in various list and for searching it has been declared as SearchItem with a itemID.
Making the ui more attractive and testing the search ui correctly run.

## DAY 19
Adding the ui page for friend apply request page that record name ,nickname ,and tag, the tag class divides into the tag child and tag added place when the given tags being chosen it will change into state clicked then it generate a new label at the tag place to show that the label being chosen.

## DAY 20
Adding grpc channel connection inside chatserver to allow user add friend ,send message, response message function , but no logic yet
By now chatserver can build the connection with anothe chatserver with grpc , and token verification in redis for chatserver is done

## DAY 21
Fixing bug in the pool server inside status. When initialization , the servers will connect to redis and put its connection count inside redis ,while the statusserver read and find the 
smallest connection server , then i the server increases its count in redis

## DAY 22
Adding connection of slot and signal in ui to allow the addfriend can be sent in tcp and search friend can also send to chatserver via tcp

## DAY 23
Adding the backend logic in chatserver, logicsystem first save the request and relationship of adding friend inside database m then continue to search at the redis to see whether the user
at which server, if find , first compair the address to ensure that the request id is same server with the acceot id or not, if same , go for user manager to get the session and send the
request, else call the chatservice grpc to get connection from server grpc connection pool , then call notify add friend , at the response side , chatserver find whether the user is online
or not , if online create and send a request toward the frontend  , else just return

## DAY 24
Fixing bug in why when on different server adding friend , no notifyaddfriend run , the bug is due to miss using of sender_id as receiver_id in receiver server , so the receiver dont get
any notifications, therefore the bug is fixed, and the authentification ui page for qt is done , and next is add authentication logic.

## DAY 25
Adding auth friend request handle in chatserver ,when the accept side of request authen the request, it will first find the basic information for the request user and give to the authen user
for qt to develop its name and logo , then it will use grpc to connect with the req server to notify the request side , then it will send the information of authen user to the requested
side for the qt to develop and notify

## DAY 26
Adding login logic when the qt login , chatserver get the apply friend list and friend list from sql and then return to the qt, qt then process and add item shown ui at the contact user 
list and chat user list to allow the ui efficiency

## DAY 27
Adding a fileserver logic to allow the the transfer of file on qt , first qt send a request to chatserver , the chatserver process the file with the md5 generated by the qt , then it 
get the fileserver ip address (todo : can save inside mysql the file with the fileserver it save on), the chatserver through grpc will ask the token from file server, and return back to qt , then qt get the signal, through a build class named uploader 
,cut the file into package by package through chunk read , it will send the header with token to the fileserver , then it will send the file by read , send , read again process to reduce 
ram usage of computer, then at the fileserver side it then get the file info from the redis that save by gateserver , then save as a directory , then return a success for ui design
For downloading it is the same , the qt will get info from chatserver, sending info to fileserver through downloader it will connect to~ fileserver , getr file and then save the file

## DAY 28
Setting and renewing the full logic for saving the chat memory and message inside the mysql databse , the session is identified by a thread id with private chat type and group chat type 
, and also the message id is being saved with its content while file message has its id links to a further database which store the url , md5 and other file info , then adding full logic 
of return the message before during log in and the qt client side logic

## DAY 29
Adding the logic inside client side to receive respond from the server to identify the message is being send successfully or not  then continue with the ui logic 