import hex_logger
import os
import time
import threading
from rich.live import Live

def displayTask(instance):
    with Live(instance.render_table(), auto_refresh=False, screen=True) as live:
        while True:
            live.update(instance.render_table(), refresh=True)
            time.sleep(0.1)

log_instance = hex_logger.hex_logger(  port = 'COM8',
                            baudrate = 3000000,
                            symbol_file = '../hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang/debug_symbols.yaml',
                            project_root = '../hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang')

log_instance.open()

displayThread = threading.Thread(target=displayTask, args=(log_instance,))
displayThread.start()

while True:
    log_instance.process()

displayThread.join()