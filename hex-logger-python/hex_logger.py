import serial

import yaml

import os

import struct

import time

import re

import fnmatch

import pandas as pd

from rich.live import Live

from rich.table import Table

from rich.text import Text

 

class hex_logger:

 

    class bcolors:

        INFO = '\033[34m'

        WARNING = '\033[93m'

        ERROR = '\033[31m'

        DEBUG = '\033[32m'

        ENDC = '\033[0m'

 

    def find(self, pattern, path):

 

        result = []

 

        for root, dirs, files in os.walk(path):

 

            for name in files:

 

                if fnmatch.fnmatch(name, pattern):

 

                    result.append(os.path.join(root, name))

 

        return result

 

    def __init__(self, port, baudrate, symbol_file, project_root, logger = 'hex_logger.log'):

        self.port = port

        self.baudrate = baudrate

        self.serial = None

        self.start_timestamp = 0

        self.logger = open(logger, 'w')

       

        file = open(symbol_file, 'r')

        contents = yaml.safe_load(file)

 

        self.symbol_info_list = []

 

        # Debug symbol list is organized as follows

        # 1. Symbol index

        # 2. Symbol name

        # 3. Description

        # 4. Data type

        # 5. Value

        # 6. Level

        # 7. Timestamp

        # 8. C source code reference

 

        symbol_names = []

 

        # Get symbol names.

        for entry in contents['debug_symbols']:

            symbol_names.append(entry)

 

        index = 0

 

        for name in symbol_names:

            self.symbol_info_list.append( [str(index),

                                           name,

                                          contents['debug_symbols'][name]['type'],

                                          contents['debug_symbols'][name]['description'], '', '', 0, '' ] )

            index = index + 1

 

        # Generate the header file containing symbol index required by the DUT.

 

        file = open(project_root + '/debug_symbols.h', 'w')

 

        file.write("#ifndef __DEBUG_SYMBOLS_H__\n")

        file.write("#define __DEBUG_SYMBOLS_H__\n\n")

 

        for entry in self.symbol_info_list:

            file.write(f"#define DEBUG_SYMBOL_{entry[1]}_index  {entry[0]}\n")

            file.write(f"#define DEBUG_SYMBOL_{entry[1]}_type {entry[2].upper()}\n")

 

        file.write("\n\n#endif /* __DEBUG_SYMBOLS_H__ */\n")

 

        ## Get the file indices for files which are marked for logging.

        root = os.path.dirname(os.path.abspath(project_root))

        seen = {}

 

        ## Get debug symbols

        self.MARKER_RE = re.compile(r'\bHEX_LOGGER_FILE_MARKER\s*\(\s*(\d+)\s*\)')

 

        self.file_list = []

 

        for c_file in self.find('*.c', root):

            c_file = os.path.abspath(c_file)

 

            with open(c_file, encoding='utf-8', errors='replace') as f:

 

                for line in f:

 

                    m = self.MARKER_RE.search(line)

 

                    if m:

 

                        file_id = int(m.group(1))

 

                        if file_id in seen:

 

                            raise ValueError(

 

                                f"Duplicate file marker {file_id}: {seen[file_id]} and {c_file}")

 

                        seen[file_id] = c_file

 

                        self.file_list.append([file_id, c_file])

 

    def open(self):

        self.serial = serial.Serial(port = self.port, baudrate = self.baudrate, timeout = 1.0)

        self.wait_for_first_frame()

        self.start_timestamp = time.perf_counter()

 

    def wait_for_first_frame(self):

        previous = b'\x00'

        current = b'\x00'

        start_found = False

        end_found = False

        counter = 0

 

        while(True):

            current = self.serial.read(1)

 

            if( previous == b'\xde' and current == b'\xad' ):

                start_found = True          

            elif( previous == b'\x1a' and current == b'\xfe' and (counter >= 9)):

                end_found = True

            else:

                counter = counter + 1

 

            if(start_found and end_found):

                break

 

            previous = current

 

    def read_packet(self):

       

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

            x = self.serial.read(1)

 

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

 

        return packet

 

    def extract_packet_info(self, packet):

 

        level = packet[0][0]

        file_index = (packet[1][0] << 8) | packet[2][0]

        line_number = (packet[3][0] << 8) | packet[4][0]

        param_number = (packet[5][0] << 8) | packet[6][0]

        payload_length = packet[7][0]

        payload = []

 

        for index in range(0, payload_length):

            payload.append(packet[8 + index][0])

 

        info = [level, file_index, line_number, param_number, payload_length, payload]

 

        return info

   

    def update_symbol_info(self, packet_info):

 

        # Packet information is organized in the following format        

        # level = packet[0][0]

        # file_index = (packet[1][0] << 8) | packet[2][0]

        # line_number = (packet[3][0] << 8) | packet[4][0]

        # param_number = (packet[5][0] << 8) | packet[6][0]

        # payload_length = packet[7][0]

        # payload = []

 

        index = packet_info[3]

        file_index = packet_info[1]

        line_number = packet_info[2]

 

        symbol_info = self.symbol_info_list[index]

        payload = packet_info[5]

 

        if( packet_info[0] == 0 ):

            self.symbol_info_list[index][5] = 'INFO'

        elif( packet_info[0] == 1 ):

            self.symbol_info_list[index][5] = 'WARN'

        elif( packet_info[0] == 2 ):

            self.symbol_info_list[index][5] = 'ERROR'

        elif( packet_info[0] == 3 ):

            self.symbol_info_list[index][5] = 'DEBUG'

 

        if symbol_info[2] == 'u8' or symbol_info[2] == 'U8':

            symbol_info[4] = str(struct.unpack('>B', bytes(payload))[0], )

        elif symbol_info[2] == 'i8' or symbol_info[2] == 'I8':

            symbol_info[4] = str(struct.unpack('>b', bytes(payload))[0])

        elif symbol_info[2] == 'u16' or symbol_info[2] == 'U16':

            symbol_info[4] = str(struct.unpack('>H', bytes(payload))[0])

        elif symbol_info[2] == 'i16' or symbol_info[2] == 'I16':

            symbol_info[4] = str(struct.unpack('>h', bytes(payload))[0])

        elif symbol_info[2] == 'u32' or symbol_info[2] == 'U32':

            symbol_info[4] = str(struct.unpack('>I', bytes(payload))[0])

        elif symbol_info[2] == 'i32' or symbol_info[2] == 'I32':

            symbol_info[4] = str(struct.unpack('>i', bytes(payload))[0])

        elif symbol_info[2] == 'u64' or symbol_info[2] == 'U64':

            symbol_info[4] = str(struct.unpack('>Q', bytes(payload))[0])

        elif symbol_info[2] == 'i64' or symbol_info[2] == 'I64':

            symbol_info[4] = str(struct.unpack('>q', bytes(payload))[0])

        elif symbol_info[2] == 'float' or symbol_info[2] == 'FLOAT':

            symbol_info[4] = str(struct.unpack('>f', bytes(payload))[0])

        elif symbol_info[2] == 'double' or symbol_info[2] == 'DOUBLE':

            symbol_info[4] = str(struct.unpack('>d', bytes(payload))[0])

        elif symbol_info[2] == 'string' or symbol_info[2] == 'STRING':

            symbol_info[4] = bytes(payload).decode('utf-8')

 

        symbol_info[6] = time.perf_counter() - self.start_timestamp

 

        file_name = ''

 

        for entry in self.file_list:

            if entry[0] == file_index:

                file_name = entry[1]

                break

 

        symbol_info[7] = file_name + ':' + str(line_number)

 

        return symbol_info

   

    def process(self):

        # Debug symbol list is organized as follows

        # 1. Symbol index

        # 2. Symbol name

        # 3. Description

        # 4. Data type

        # 5. Value

        # 6. Level

        # 7. Timestamp

        # 8. C source code reference

 

        symbol_info = self.update_symbol_info(self.extract_packet_info(self.read_packet()))

        self.logger.write(f"{symbol_info[6]},{symbol_info[7]},{symbol_info[5]},{symbol_info[1]},{symbol_info[4]}\n")

 

    def get_symbol_table(self):

 

        table = []

 

        for symbol_info in self.symbol_info_list:

            table.append([symbol_info[6],symbol_info[7],symbol_info[5],symbol_info[1],symbol_info[4]])

       

        return table

 

    def get_log_level_color(self, level):

        if level == 'INFO':

            return self.bcolors.INFO

       

        if level == 'WARN':

            return self.bcolors.WARNING

 

        if level == 'ERROR':

            return self.bcolors.ERROR

 

        if level == 'DEBUG':

            return self.bcolors.DEBUG

 

        return self.bcolors.DEBUG

 

    def print_symbol_table(self):

       

        table = self.get_symbol_table()

 

        headers = ['Symbol', 'Value', 'Log Level', 'Timestamp', 'File']

 

        # Keep cells as plain text so widths are computed from visible characters only.

        rows = [[str(entry[3]), str(entry[4]), str(entry[2]), str(entry[0]), str(entry[1])] for entry in table]

        levels = [entry[2] for entry in table]

 

        widths = [max(len(h), *(len(r[i]) for r in rows)) if rows else len(h)

                  for i, h in enumerate(headers)]

 

        def fmt(cells, level=None):

            # Pad first (on plain text), then wrap the cell in color codes.

            out = []

            for i, cell in enumerate(cells):

                padded = cell.rjust(widths[i])

                if i == 2 and level is not None:

                    padded = self.get_log_level_color(level) + padded + self.bcolors.ENDC

                out.append(padded)

            return '  '.join(out)

 

        print(fmt(headers))

        for row, level in zip(rows, levels):

            print(fmt(row, level))

 

    def render_table(self):

       

        table = self.get_symbol_table()

 

        level_styles = {'INFO': 'blue', 'WARN': 'yellow', 'ERROR': 'red', 'DEBUG': 'green'}

 

        t = Table()

 

        for h in ('Symbol', 'Value', 'Log Level', 'Timestamp', 'File'):

            t.add_column(h, justify='right', no_wrap=True)

        for entry in table:

            level = str(entry[2])

            t.add_row(str(entry[3]), str(entry[4]),

                      Text(level, style=level_styles.get(level, 'green')),

                      str(entry[0]), str(entry[1]))

 

        return t