# System Requirement
## Project overview
    Building the security camera is the target of this project.
    Following is main features of this project:
        - Streaming camera into the local webside
        - Secure Boot, the application app need to be verify before jump from bootmanager
        - Firmware can be update over-the-air.

## Feature 1: Streaming camera into local webside
    ### Local webside requirements
        -   SysReq1: The local webside provide authentication mechanism (user name and  password)
        -   SysReq2: Provide mechanism to connect to Esp-cam and get frame from it.
                SwReq_1  Use HTTP/1.1 + MJPEG streaming (persistent socket, multipart/x-mixed-replace) for the communication between webrowser and server
        -   SysReq3: Webserver frontend has streaming interface.
    

