import serial

def wait_for_first_frame(s):
    previous = b'\x00'
    current = b'\x00'
    start_found = False
    end_found = False
    counter = 0

    while(True):
        current = s.read(1)

        if( previous == b'\xde' and current == b'\xad' ):
            start_found = True           
        elif( previous == b'\x1a' and current == b'\xfe' and (counter >= 9)):
            end_found = True
        else:
            counter = counter + 1

        if(start_found and end_found):
            break

        previous = current

def read_packet(s):
    
    sof_1_received = False
    sof_2_received = False
    eof_1_received = False
    eof_2_received = False
    header_received = False
    payload_received = False
    counter = 0
    payload_length = 0

    packet = []

    while(True):
        x = s.read(1)

        if((x == b'\xde') and (sof_1_received == False) and sof_2_received == False):
            sof_1_received = True
        elif((x == b'\xad') and (sof_1_received == True) and (sof_2_received == False)):
            sof_2_received = True
        elif((counter < 8) and (header_received == False) and sof_1_received and sof_2_received):
            packet.append(x)
            counter = counter + 1

            if(counter == 8):
                counter = 0
                payload_length = packet[7][0]
                print(packet)
                header_received = True

        elif((header_received == True) and counter < payload_length):
            packet.append(x)
            counter = counter + 1

            if(counter == payload_length):
                payload_received = True
        elif( payload_received == True):
            if(x == b'\x1a' and eof_1_received == False and eof_2_received == False):
                eof_1_received = True

            if(x == b'\xfe' and eof_1_received == True and eof_2_received == False):
                eof_2_received = True
        
        if eof_1_received and eof_2_received:
            break

s = serial.Serial(port = 'COM8', baudrate = 3000000, timeout = 1.0)

wait_for_first_frame(s)
read_packet(s)

s.close()