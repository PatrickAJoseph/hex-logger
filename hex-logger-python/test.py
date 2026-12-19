import hex_logger

log_instance = hex_logger.hex_logger(  port = 'COM8', 
                            baudrate = 3000000, 
                            symbol_file = '../hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang/debug_symbols.yaml',
                            project_root = '../hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang')

log_instance.open()

for i in range(0, 100):
    log_instance.process()
    print(log_instance.get_symbol_table())