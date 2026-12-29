# hex-logger
A minimal hexadecimal logger utility to get logs from devices.

## Objective
To develop a simple hexadecimal logger tool which prints values of variables
in the source code in a classic debugger-style debugger interface and also
prints logs. Logs should be sent to host PC through a transport layer of the
users choice such as UART/ITM.

## Packet structure
The log packet starts with a synchronization byte sequence (0xDEAD) followed by
the log level and then file index (16-bit number) which indicates the index of the file 
in which thelog is present. The next field is the line number in the file at which 
the log is added (16-bit number). The next field is the parameter number (16-bit number).
The next field contains the payload length (8-bit). The next field contains the payload
which can be a parameter value or a log string. The packet ends with another
synchronization byte sequence (0x1AFE) indicating the end of a packet.

## Supported log levels
The following log levels are supported: ERROR, WARNING, INFO, DEBUG.

## Host PC tool
The host PC tool can monitor and log the incoming log packets from the device through
the required interface. Currently, only UART interface is supported. It is also used
to generate the debug symbols and for generating the file indices for the C code base.

![Output](images/output.png)