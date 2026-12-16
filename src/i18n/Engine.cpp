#include "Engine.hpp"

static Hyprutils::I18n::CI18nEngine engine;
static std::string                  engineLocale;

// keep the locales in the same order, with the keys in the order of the enum
void I18n::initEngine() {
    engine.setFallbackLocale("en_US");
    engineLocale = engine.getSystemLocale().locale();

    // en_US (English)
    engine.registerEntry("en_US", TXT_KEY_TITLE, "System Monitor");

    engine.registerEntry("en_US", TXT_KEY_TAB_PROCESSES, "Processes");
    engine.registerEntry("en_US", TXT_KEY_TAB_UTILIZATION, "Utilization");

    engine.registerEntry("en_US", TXT_KEY_COLUMN_NAME, "Name");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_PID, "PID");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_USER, "User");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_CPU, "CPU");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_MEMORY, "Memory");

    engine.registerEntry("en_US", TXT_KEY_MENU_END, "End {name}");
    engine.registerEntry("en_US", TXT_KEY_MENU_KILL, "Kill {name}");

    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_CPU, "CPU");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_CORE, "Core {index}");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_MEMORY, "Memory");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_SWAP, "Swap");
    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_USED, "{used} of {total}");

    engine.registerEntry("en_US", TXT_KEY_MENU_ABOUT, "About");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_VERSION, "Version {version}");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_COMMIT, "Commit {commit} from {date}");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_BUILT_AGAINST, "Built against {libraries}");
    engine.registerEntry("en_US", TXT_KEY_ABOUT_COMPILER, "Compiled with {compiler}");
    engine.registerEntry("en_US", TXT_KEY_CLOSE, "Close");

    engine.registerEntry("en_US", TXT_KEY_MENU_SHOW_KERNEL, "Show kernel threads");
    engine.registerEntry("en_US", TXT_KEY_MENU_HIDE_KERNEL, "Hide kernel threads");

    engine.registerEntry("en_US", TXT_KEY_APPS, "Apps ({count})");
    engine.registerEntry("en_US", TXT_KEY_BACKGROUND_PROCESSES, "Background processes ({count})");

    engine.registerEntry("en_US", TXT_KEY_STAT_UTILIZATION, "Utilization");
    engine.registerEntry("en_US", TXT_KEY_STAT_SPEED, "Speed");
    engine.registerEntry("en_US", TXT_KEY_STAT_MAX_SPEED, "Max speed");
    engine.registerEntry("en_US", TXT_KEY_STAT_PROCESSES, "Processes");
    engine.registerEntry("en_US", TXT_KEY_STAT_THREADS, "Threads");
    engine.registerEntry("en_US", TXT_KEY_STAT_UPTIME, "Up time");
    engine.registerEntry("en_US", TXT_KEY_STAT_CORES, "Cores");
    engine.registerEntry("en_US", TXT_KEY_STAT_LOGICAL_PROCESSORS, "Logical processors");
    engine.registerEntry("en_US", TXT_KEY_STAT_CACHE, "L{level} cache");

    engine.registerEntry("en_US", TXT_KEY_STAT_IN_USE, "In use");
    engine.registerEntry("en_US", TXT_KEY_STAT_AVAILABLE, "Available");
    engine.registerEntry("en_US", TXT_KEY_STAT_COMMITTED, "Committed");
    engine.registerEntry("en_US", TXT_KEY_STAT_CACHED, "Cached");
    engine.registerEntry("en_US", TXT_KEY_STAT_MODIFIED, "Modified");
    engine.registerEntry("en_US", TXT_KEY_STAT_SHARED, "Shared");
    engine.registerEntry("en_US", TXT_KEY_STAT_KERNEL_RECLAIMABLE, "Kernel, reclaimable");
    engine.registerEntry("en_US", TXT_KEY_STAT_KERNEL_UNRECLAIMABLE, "Kernel, unreclaimable");
    engine.registerEntry("en_US", TXT_KEY_STAT_FREE, "Free");

    engine.registerEntry("en_US", TXT_KEY_GRAPH_UTILIZATION, "% Utilization");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_MEMORY, "Memory usage");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_SWAP, "Swap usage");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_SECONDS, "{seconds} seconds");

    engine.registerEntry("en_US", TXT_KEY_DETAILS_STATE, "State");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_RUNNING_FOR, "Running for");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_CPU_TIME, "CPU time");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_PRIORITY, "Priority");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_NICE, "Nice");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_POLICY, "Scheduling");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_PARENT, "Parent");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_PRIVATE_MEMORY, "Private memory");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_FILE_MEMORY, "File memory");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_VIRTUAL_MEMORY, "Virtual memory");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_PEAK_MEMORY, "Peak memory");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_READ, "Read");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_WRITTEN, "Written");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_OPEN_FILES, "Open files");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_OOM_SCORE, "OOM score");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_SWITCHES, "Context switches");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_COMMAND, "Command: {command}");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_EXECUTABLE, "Executable: {path}");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_DIRECTORY, "Working directory: {path}");
    engine.registerEntry("en_US", TXT_KEY_STATE_RUNNING, "Running");
    engine.registerEntry("en_US", TXT_KEY_STATE_SLEEPING, "Sleeping");
    engine.registerEntry("en_US", TXT_KEY_STATE_WAITING, "Waiting");
    engine.registerEntry("en_US", TXT_KEY_STATE_ZOMBIE, "Zombie");
    engine.registerEntry("en_US", TXT_KEY_STATE_STOPPED, "Stopped");
    engine.registerEntry("en_US", TXT_KEY_STATE_IDLE, "Idle");

    engine.registerEntry("en_US", TXT_KEY_DISK_TITLE, "Disk {name}");
    engine.registerEntry("en_US", TXT_KEY_DISK_SSD, "SSD");
    engine.registerEntry("en_US", TXT_KEY_DISK_HDD, "HDD");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_ACTIVE_TIME, "Active time");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_TRANSFER, "Transfer rate");
    engine.registerEntry("en_US", TXT_KEY_STAT_RESPONSE_TIME, "Average response time");
    engine.registerEntry("en_US", TXT_KEY_STAT_READ_SPEED, "Read speed");
    engine.registerEntry("en_US", TXT_KEY_STAT_WRITE_SPEED, "Write speed");
    engine.registerEntry("en_US", TXT_KEY_STAT_CAPACITY, "Capacity");
    engine.registerEntry("en_US", TXT_KEY_STAT_TYPE, "Type");
    engine.registerEntry("en_US", TXT_KEY_DISK_VOLUME, "{mount} ({type}): {free} free of {total}");
    engine.registerEntry("en_US", TXT_KEY_MILLISECONDS, "{ms} ms");

    engine.registerEntry("en_US", TXT_KEY_NET_ETHERNET, "Ethernet {name}");
    engine.registerEntry("en_US", TXT_KEY_NET_WIFI, "Wi-Fi {name}");
    engine.registerEntry("en_US", TXT_KEY_NET_DISCONNECTED, "Disconnected");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_THROUGHPUT, "Throughput");
    engine.registerEntry("en_US", TXT_KEY_NET_SEND, "Send");
    engine.registerEntry("en_US", TXT_KEY_NET_RECEIVE, "Receive");
    engine.registerEntry("en_US", TXT_KEY_NET_SENT, "Sent");
    engine.registerEntry("en_US", TXT_KEY_NET_RECEIVED, "Received");
    engine.registerEntry("en_US", TXT_KEY_NET_LINK_SPEED, "Link speed");
    engine.registerEntry("en_US", TXT_KEY_NET_MAC, "MAC address");
    engine.registerEntry("en_US", TXT_KEY_NET_IPV4, "IPv4: {addresses}");
    engine.registerEntry("en_US", TXT_KEY_NET_IPV6, "IPv6: {addresses}");
    engine.registerEntry("en_US", TXT_KEY_MENU_SHOW_VIRTUAL, "Show virtual network interfaces");
    engine.registerEntry("en_US", TXT_KEY_MENU_HIDE_VIRTUAL, "Hide virtual network interfaces");

    engine.registerEntry("en_US", TXT_KEY_STAT_TEMPERATURE, "Temperature");

    engine.registerEntry("en_US", TXT_KEY_GPU_TITLE, "GPU {name}");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_DEDICATED, "Dedicated memory usage");
    engine.registerEntry("en_US", TXT_KEY_STAT_DEDICATED, "Dedicated memory");
    engine.registerEntry("en_US", TXT_KEY_STAT_SHARED_GPU, "Shared memory");
    engine.registerEntry("en_US", TXT_KEY_STAT_CLOCK, "Clock");
    engine.registerEntry("en_US", TXT_KEY_STAT_MEMORY_CLOCK, "Memory clock");
    engine.registerEntry("en_US", TXT_KEY_STAT_POWER, "Power");
    engine.registerEntry("en_US", TXT_KEY_STAT_FAN, "Fan");
    engine.registerEntry("en_US", TXT_KEY_RPM, "{rpm} RPM");

    engine.registerEntry("en_US", TXT_KEY_STAT_STALLED, "Stalled");
    engine.registerEntry("en_US", TXT_KEY_STAT_IO_STALLED, "I/O stalled");

    engine.registerEntry("en_US", TXT_KEY_BATTERY_TITLE, "Battery {name}");
    engine.registerEntry("en_US", TXT_KEY_BATTERY_CHARGING, "Charging");
    engine.registerEntry("en_US", TXT_KEY_BATTERY_DISCHARGING, "Discharging");
    engine.registerEntry("en_US", TXT_KEY_BATTERY_NOT_CHARGING, "Not charging");
    engine.registerEntry("en_US", TXT_KEY_BATTERY_FULL, "Full");
    engine.registerEntry("en_US", TXT_KEY_BATTERY_UNKNOWN, "Unknown");
    engine.registerEntry("en_US", TXT_KEY_BATTERY_PERIPHERAL, "Peripheral");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_CHARGE, "Charge");
    engine.registerEntry("en_US", TXT_KEY_STAT_STATUS, "Status");
    engine.registerEntry("en_US", TXT_KEY_STAT_TIME_LEFT, "Time left");
    engine.registerEntry("en_US", TXT_KEY_STAT_ENERGY, "Energy");
    engine.registerEntry("en_US", TXT_KEY_STAT_HEALTH, "Health");

    engine.registerEntry("en_US", TXT_KEY_SEARCH_PROCESSES, "Search by name, command, PID or user");

    engine.registerEntry("en_US", TXT_KEY_COLUMN_DISK, "Disk");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_GPU, "GPU");

    engine.registerEntry("en_US", TXT_KEY_MENU_SUSPEND, "Suspend {name}");
    engine.registerEntry("en_US", TXT_KEY_MENU_RESUME, "Resume {name}");
    engine.registerEntry("en_US", TXT_KEY_MENU_RAISE_PRIORITY, "Raise priority");
    engine.registerEntry("en_US", TXT_KEY_MENU_LOWER_PRIORITY, "Lower priority");
    engine.registerEntry("en_US", TXT_KEY_MENU_COPY_COMMAND, "Copy command line");
    engine.registerEntry("en_US", TXT_KEY_MENU_OPEN_LOCATION, "Open file location");

    engine.registerEntry("en_US", TXT_KEY_MENU_INTERVAL, "Update every {interval}");

    engine.registerEntry("en_US", TXT_KEY_COLUMN_NICE, "Nice");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_THREADS, "Threads");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_RUNNING_FOR, "Running for");
    engine.registerEntry("en_US", TXT_KEY_COLUMN_SWAP, "Swap");
    engine.registerEntry("en_US", TXT_KEY_MENU_COLUMN, "{column} column");

    engine.registerEntry("en_US", TXT_KEY_DETAILS_UNIT, "Unit: {unit}");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_CONTAINER, "Container: {container}");

    engine.registerEntry("en_US", TXT_KEY_DETAILS_CONNECTIONS, "Connections");
    engine.registerEntry("en_US", TXT_KEY_DETAILS_MORE_CONNECTIONS, "and {count} more");
    engine.registerEntry("en_US", TXT_KEY_CONNECTION_LISTENING, "Listening");
    engine.registerEntry("en_US", TXT_KEY_CONNECTION_ESTABLISHED, "Established");
    engine.registerEntry("en_US", TXT_KEY_CONNECTION_CONNECTING, "Connecting");
    engine.registerEntry("en_US", TXT_KEY_CONNECTION_CLOSING, "Closing");

    engine.registerEntry("en_US", TXT_KEY_UTILIZATION_SENSORS, "Sensors");
    engine.registerEntry("en_US", TXT_KEY_GRAPH_HOTTEST, "Hottest temperature");
    engine.registerEntry("en_US", TXT_KEY_SENSOR_TEMPERATURE, "Temperature {index}");
    engine.registerEntry("en_US", TXT_KEY_SENSOR_FAN, "Fan {index}");

    engine.registerEntry("en_US", TXT_KEY_SWAP_COMPRESSED, "{name}: {original} compressed to {compressed} ({ratio}×)");

    engine.registerEntry("en_US", TXT_KEY_STAT_CYCLES, "Cycles");

    engine.registerEntry("en_US", TXT_KEY_NET_SIGNAL, "Signal");

    // pl_PL (Polish)
    engine.registerEntry("pl_PL", TXT_KEY_TITLE, "Monitor systemu");

    engine.registerEntry("pl_PL", TXT_KEY_TAB_PROCESSES, "Procesy");
    engine.registerEntry("pl_PL", TXT_KEY_TAB_UTILIZATION, "Wykorzystanie");

    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_NAME, "Nazwa");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_USER, "Użytkownik");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_MEMORY, "Pamięć");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_END, "Zakończ {name}");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_KILL, "Zabij {name}");

    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_CPU, "Procesor");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_CORE, "Rdzeń {index}");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_MEMORY, "Pamięć");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_SWAP, "Pamięć wymiany");
    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_USED, "{used} z {total}");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_ABOUT, "O programie");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_VERSION, "Wersja {version}");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_COMMIT, "Commit {commit} z {date}");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_BUILT_AGAINST, "Zbudowano z {libraries}");
    engine.registerEntry("pl_PL", TXT_KEY_ABOUT_COMPILER, "Skompilowano przez {compiler}");
    engine.registerEntry("pl_PL", TXT_KEY_CLOSE, "Zamknij");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_SHOW_KERNEL, "Pokaż wątki jądra");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_HIDE_KERNEL, "Ukryj wątki jądra");

    engine.registerEntry("pl_PL", TXT_KEY_APPS, "Aplikacje ({count})");
    engine.registerEntry("pl_PL", TXT_KEY_BACKGROUND_PROCESSES, "Procesy w tle ({count})");

    engine.registerEntry("pl_PL", TXT_KEY_STAT_UTILIZATION, "Wykorzystanie");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_SPEED, "Szybkość");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_MAX_SPEED, "Maks. szybkość");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_PROCESSES, "Procesy");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_THREADS, "Wątki");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_UPTIME, "Czas pracy");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CORES, "Rdzenie");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_LOGICAL_PROCESSORS, "Procesory logiczne");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CACHE, "Pamięć podręczna L{level}");

    engine.registerEntry("pl_PL", TXT_KEY_STAT_IN_USE, "W użyciu");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_AVAILABLE, "Dostępna");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_COMMITTED, "Przydzielona");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CACHED, "W pamięci podręcznej");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_MODIFIED, "Zmodyfikowana");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_SHARED, "Współdzielona");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_KERNEL_RECLAIMABLE, "Jądro, do odzyskania");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_KERNEL_UNRECLAIMABLE, "Jądro, nie do odzyskania");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_FREE, "Wolna");

    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_UTILIZATION, "% wykorzystania");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_MEMORY, "Użycie pamięci");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_SWAP, "Użycie pamięci wymiany");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_SECONDS, "{seconds} sekund");

    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_STATE, "Stan");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_RUNNING_FOR, "Działa od");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_CPU_TIME, "Czas procesora");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_PRIORITY, "Priorytet");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_NICE, "Nice");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_POLICY, "Szeregowanie");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_PARENT, "Rodzic");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_PRIVATE_MEMORY, "Pamięć prywatna");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_FILE_MEMORY, "Pamięć plików");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_VIRTUAL_MEMORY, "Pamięć wirtualna");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_PEAK_MEMORY, "Szczytowa pamięć");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_READ, "Odczytano");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_WRITTEN, "Zapisano");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_OPEN_FILES, "Otwarte pliki");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_OOM_SCORE, "Wynik OOM");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_SWITCHES, "Przełączenia kontekstu");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_COMMAND, "Polecenie: {command}");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_EXECUTABLE, "Plik wykonywalny: {path}");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_DIRECTORY, "Katalog roboczy: {path}");
    engine.registerEntry("pl_PL", TXT_KEY_STATE_RUNNING, "Działa");
    engine.registerEntry("pl_PL", TXT_KEY_STATE_SLEEPING, "Uśpiony");
    engine.registerEntry("pl_PL", TXT_KEY_STATE_WAITING, "Czeka");
    engine.registerEntry("pl_PL", TXT_KEY_STATE_ZOMBIE, "Zombie");
    engine.registerEntry("pl_PL", TXT_KEY_STATE_STOPPED, "Zatrzymany");
    engine.registerEntry("pl_PL", TXT_KEY_STATE_IDLE, "Bezczynny");

    engine.registerEntry("pl_PL", TXT_KEY_DISK_TITLE, "Dysk {name}");
    engine.registerEntry("pl_PL", TXT_KEY_DISK_SSD, "SSD");
    engine.registerEntry("pl_PL", TXT_KEY_DISK_HDD, "HDD");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_ACTIVE_TIME, "Czas aktywności");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_TRANSFER, "Szybkość transferu");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_RESPONSE_TIME, "Średni czas odpowiedzi");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_READ_SPEED, "Szybkość odczytu");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_WRITE_SPEED, "Szybkość zapisu");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CAPACITY, "Pojemność");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_TYPE, "Typ");
    engine.registerEntry("pl_PL", TXT_KEY_DISK_VOLUME, "{mount} ({type}): {free} wolne z {total}");
    engine.registerEntry("pl_PL", TXT_KEY_MILLISECONDS, "{ms} ms");

    engine.registerEntry("pl_PL", TXT_KEY_NET_ETHERNET, "Ethernet {name}");
    engine.registerEntry("pl_PL", TXT_KEY_NET_WIFI, "Wi-Fi {name}");
    engine.registerEntry("pl_PL", TXT_KEY_NET_DISCONNECTED, "Rozłączono");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_THROUGHPUT, "Przepustowość");
    engine.registerEntry("pl_PL", TXT_KEY_NET_SEND, "Wysyłanie");
    engine.registerEntry("pl_PL", TXT_KEY_NET_RECEIVE, "Odbieranie");
    engine.registerEntry("pl_PL", TXT_KEY_NET_SENT, "Wysłano");
    engine.registerEntry("pl_PL", TXT_KEY_NET_RECEIVED, "Odebrano");
    engine.registerEntry("pl_PL", TXT_KEY_NET_LINK_SPEED, "Szybkość łącza");
    engine.registerEntry("pl_PL", TXT_KEY_NET_MAC, "Adres MAC");
    engine.registerEntry("pl_PL", TXT_KEY_NET_IPV4, "IPv4: {addresses}");
    engine.registerEntry("pl_PL", TXT_KEY_NET_IPV6, "IPv6: {addresses}");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_SHOW_VIRTUAL, "Pokaż wirtualne interfejsy sieciowe");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_HIDE_VIRTUAL, "Ukryj wirtualne interfejsy sieciowe");

    engine.registerEntry("pl_PL", TXT_KEY_STAT_TEMPERATURE, "Temperatura");

    engine.registerEntry("pl_PL", TXT_KEY_GPU_TITLE, "GPU {name}");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_DEDICATED, "Użycie pamięci dedykowanej");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_DEDICATED, "Pamięć dedykowana");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_SHARED_GPU, "Pamięć współdzielona");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_CLOCK, "Taktowanie");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_MEMORY_CLOCK, "Taktowanie pamięci");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_POWER, "Moc");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_FAN, "Wentylator");
    engine.registerEntry("pl_PL", TXT_KEY_RPM, "{rpm} obr./min");

    engine.registerEntry("pl_PL", TXT_KEY_STAT_STALLED, "Wstrzymane");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_IO_STALLED, "Wstrzymane I/O");

    engine.registerEntry("pl_PL", TXT_KEY_BATTERY_TITLE, "Bateria {name}");
    engine.registerEntry("pl_PL", TXT_KEY_BATTERY_CHARGING, "Ładowanie");
    engine.registerEntry("pl_PL", TXT_KEY_BATTERY_DISCHARGING, "Rozładowywanie");
    engine.registerEntry("pl_PL", TXT_KEY_BATTERY_NOT_CHARGING, "Nie ładuje się");
    engine.registerEntry("pl_PL", TXT_KEY_BATTERY_FULL, "Naładowana");
    engine.registerEntry("pl_PL", TXT_KEY_BATTERY_UNKNOWN, "Nieznany");
    engine.registerEntry("pl_PL", TXT_KEY_BATTERY_PERIPHERAL, "Urządzenie peryferyjne");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_CHARGE, "Naładowanie");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_STATUS, "Stan");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_TIME_LEFT, "Pozostały czas");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_ENERGY, "Energia");
    engine.registerEntry("pl_PL", TXT_KEY_STAT_HEALTH, "Kondycja");

    engine.registerEntry("pl_PL", TXT_KEY_SEARCH_PROCESSES, "Szukaj po nazwie, poleceniu, PID lub użytkowniku");

    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_DISK, "Dysk");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_GPU, "GPU");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_SUSPEND, "Wstrzymaj {name}");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_RESUME, "Wznów {name}");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_RAISE_PRIORITY, "Podnieś priorytet");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_LOWER_PRIORITY, "Obniż priorytet");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_COPY_COMMAND, "Kopiuj polecenie");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_OPEN_LOCATION, "Otwórz lokalizację pliku");

    engine.registerEntry("pl_PL", TXT_KEY_MENU_INTERVAL, "Odświeżaj co {interval}");

    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_NICE, "Nice");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_THREADS, "Wątki");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_RUNNING_FOR, "Działa od");
    engine.registerEntry("pl_PL", TXT_KEY_COLUMN_SWAP, "Swap");
    engine.registerEntry("pl_PL", TXT_KEY_MENU_COLUMN, "Kolumna {column}");

    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_UNIT, "Jednostka: {unit}");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_CONTAINER, "Kontener: {container}");

    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_CONNECTIONS, "Połączenia");
    engine.registerEntry("pl_PL", TXT_KEY_DETAILS_MORE_CONNECTIONS, "i {count} więcej");
    engine.registerEntry("pl_PL", TXT_KEY_CONNECTION_LISTENING, "Nasłuchuje");
    engine.registerEntry("pl_PL", TXT_KEY_CONNECTION_ESTABLISHED, "Nawiązane");
    engine.registerEntry("pl_PL", TXT_KEY_CONNECTION_CONNECTING, "Łączenie");
    engine.registerEntry("pl_PL", TXT_KEY_CONNECTION_CLOSING, "Zamykanie");

    engine.registerEntry("pl_PL", TXT_KEY_UTILIZATION_SENSORS, "Czujniki");
    engine.registerEntry("pl_PL", TXT_KEY_GRAPH_HOTTEST, "Najwyższa temperatura");
    engine.registerEntry("pl_PL", TXT_KEY_SENSOR_TEMPERATURE, "Temperatura {index}");
    engine.registerEntry("pl_PL", TXT_KEY_SENSOR_FAN, "Wentylator {index}");

    engine.registerEntry("pl_PL", TXT_KEY_SWAP_COMPRESSED, "{name}: {original} skompresowane do {compressed} ({ratio}×)");

    engine.registerEntry("pl_PL", TXT_KEY_STAT_CYCLES, "Cykle");

    engine.registerEntry("pl_PL", TXT_KEY_NET_SIGNAL, "Sygnał");

    // ja_JP (Japanese)
    engine.registerEntry("ja_JP", TXT_KEY_TITLE, "システムモニター");

    engine.registerEntry("ja_JP", TXT_KEY_TAB_PROCESSES, "プロセス");
    engine.registerEntry("ja_JP", TXT_KEY_TAB_UTILIZATION, "使用状況");

    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_NAME, "名前");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_USER, "ユーザー");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_MEMORY, "メモリ");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_END, "{name} を終了");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_KILL, "{name} を強制終了");

    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_CORE, "コア {index}");
    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_MEMORY, "メモリ");
    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_SWAP, "スワップ");
    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_USED, "{used} / {total}");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_ABOUT, "このアプリについて");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_VERSION, "バージョン {version}");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_COMMIT, "コミット {commit}（{date}）");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_BUILT_AGAINST, "{libraries} でビルド");
    engine.registerEntry("ja_JP", TXT_KEY_ABOUT_COMPILER, "{compiler} でコンパイル");
    engine.registerEntry("ja_JP", TXT_KEY_CLOSE, "閉じる");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_SHOW_KERNEL, "カーネルスレッドを表示");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_HIDE_KERNEL, "カーネルスレッドを隠す");

    engine.registerEntry("ja_JP", TXT_KEY_APPS, "アプリ（{count}）");
    engine.registerEntry("ja_JP", TXT_KEY_BACKGROUND_PROCESSES, "バックグラウンドプロセス（{count}）");

    engine.registerEntry("ja_JP", TXT_KEY_STAT_UTILIZATION, "使用率");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_SPEED, "速度");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_MAX_SPEED, "最大速度");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_PROCESSES, "プロセス");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_THREADS, "スレッド");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_UPTIME, "稼働時間");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CORES, "コア");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_LOGICAL_PROCESSORS, "論理プロセッサ");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CACHE, "L{level} キャッシュ");

    engine.registerEntry("ja_JP", TXT_KEY_STAT_IN_USE, "使用中");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_AVAILABLE, "利用可能");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_COMMITTED, "コミット済み");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CACHED, "キャッシュ済み");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_MODIFIED, "変更済み");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_SHARED, "共有");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_KERNEL_RECLAIMABLE, "カーネル（回収可能）");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_KERNEL_UNRECLAIMABLE, "カーネル（回収不可）");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_FREE, "空き");

    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_UTILIZATION, "使用率 (%)");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_MEMORY, "メモリ使用量");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_SWAP, "スワップ使用量");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_SECONDS, "{seconds} 秒");

    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_STATE, "状態");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_RUNNING_FOR, "実行時間");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_CPU_TIME, "CPU 時間");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_PRIORITY, "優先度");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_NICE, "nice 値");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_POLICY, "スケジューリング");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_PARENT, "親プロセス");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_PRIVATE_MEMORY, "プライベートメモリ");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_FILE_MEMORY, "ファイルメモリ");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_VIRTUAL_MEMORY, "仮想メモリ");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_PEAK_MEMORY, "ピークメモリ");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_READ, "読み取り");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_WRITTEN, "書き込み");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_OPEN_FILES, "開いているファイル");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_OOM_SCORE, "OOM スコア");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_SWITCHES, "コンテキストスイッチ");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_COMMAND, "コマンド: {command}");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_EXECUTABLE, "実行ファイル: {path}");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_DIRECTORY, "作業ディレクトリ: {path}");
    engine.registerEntry("ja_JP", TXT_KEY_STATE_RUNNING, "実行中");
    engine.registerEntry("ja_JP", TXT_KEY_STATE_SLEEPING, "スリープ");
    engine.registerEntry("ja_JP", TXT_KEY_STATE_WAITING, "待機中");
    engine.registerEntry("ja_JP", TXT_KEY_STATE_ZOMBIE, "ゾンビ");
    engine.registerEntry("ja_JP", TXT_KEY_STATE_STOPPED, "停止");
    engine.registerEntry("ja_JP", TXT_KEY_STATE_IDLE, "アイドル");

    engine.registerEntry("ja_JP", TXT_KEY_DISK_TITLE, "ディスク {name}");
    engine.registerEntry("ja_JP", TXT_KEY_DISK_SSD, "SSD");
    engine.registerEntry("ja_JP", TXT_KEY_DISK_HDD, "HDD");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_ACTIVE_TIME, "アクティブ時間");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_TRANSFER, "転送速度");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_RESPONSE_TIME, "平均応答時間");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_READ_SPEED, "読み取り速度");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_WRITE_SPEED, "書き込み速度");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CAPACITY, "容量");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_TYPE, "種類");
    engine.registerEntry("ja_JP", TXT_KEY_DISK_VOLUME, "{mount} ({type}): {total} 中 {free} 空き");
    engine.registerEntry("ja_JP", TXT_KEY_MILLISECONDS, "{ms} ミリ秒");

    engine.registerEntry("ja_JP", TXT_KEY_NET_ETHERNET, "イーサネット {name}");
    engine.registerEntry("ja_JP", TXT_KEY_NET_WIFI, "Wi-Fi {name}");
    engine.registerEntry("ja_JP", TXT_KEY_NET_DISCONNECTED, "未接続");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_THROUGHPUT, "スループット");
    engine.registerEntry("ja_JP", TXT_KEY_NET_SEND, "送信");
    engine.registerEntry("ja_JP", TXT_KEY_NET_RECEIVE, "受信");
    engine.registerEntry("ja_JP", TXT_KEY_NET_SENT, "送信済み");
    engine.registerEntry("ja_JP", TXT_KEY_NET_RECEIVED, "受信済み");
    engine.registerEntry("ja_JP", TXT_KEY_NET_LINK_SPEED, "リンク速度");
    engine.registerEntry("ja_JP", TXT_KEY_NET_MAC, "MAC アドレス");
    engine.registerEntry("ja_JP", TXT_KEY_NET_IPV4, "IPv4: {addresses}");
    engine.registerEntry("ja_JP", TXT_KEY_NET_IPV6, "IPv6: {addresses}");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_SHOW_VIRTUAL, "仮想ネットワークインターフェースを表示");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_HIDE_VIRTUAL, "仮想ネットワークインターフェースを隠す");

    engine.registerEntry("ja_JP", TXT_KEY_STAT_TEMPERATURE, "温度");

    engine.registerEntry("ja_JP", TXT_KEY_GPU_TITLE, "GPU {name}");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_DEDICATED, "専用メモリ使用量");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_DEDICATED, "専用メモリ");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_SHARED_GPU, "共有メモリ");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_CLOCK, "クロック");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_MEMORY_CLOCK, "メモリクロック");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_POWER, "電力");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_FAN, "ファン");
    engine.registerEntry("ja_JP", TXT_KEY_RPM, "{rpm} RPM");

    engine.registerEntry("ja_JP", TXT_KEY_STAT_STALLED, "ストール");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_IO_STALLED, "I/O ストール");

    engine.registerEntry("ja_JP", TXT_KEY_BATTERY_TITLE, "バッテリー {name}");
    engine.registerEntry("ja_JP", TXT_KEY_BATTERY_CHARGING, "充電中");
    engine.registerEntry("ja_JP", TXT_KEY_BATTERY_DISCHARGING, "放電中");
    engine.registerEntry("ja_JP", TXT_KEY_BATTERY_NOT_CHARGING, "充電していません");
    engine.registerEntry("ja_JP", TXT_KEY_BATTERY_FULL, "満充電");
    engine.registerEntry("ja_JP", TXT_KEY_BATTERY_UNKNOWN, "不明");
    engine.registerEntry("ja_JP", TXT_KEY_BATTERY_PERIPHERAL, "周辺機器");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_CHARGE, "充電量");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_STATUS, "状態");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_TIME_LEFT, "残り時間");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_ENERGY, "エネルギー");
    engine.registerEntry("ja_JP", TXT_KEY_STAT_HEALTH, "劣化度");

    engine.registerEntry("ja_JP", TXT_KEY_SEARCH_PROCESSES, "名前、コマンド、PID、ユーザーで検索");

    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_DISK, "ディスク");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_GPU, "GPU");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_SUSPEND, "{name} を一時停止");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_RESUME, "{name} を再開");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_RAISE_PRIORITY, "優先度を上げる");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_LOWER_PRIORITY, "優先度を下げる");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_COPY_COMMAND, "コマンドラインをコピー");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_OPEN_LOCATION, "ファイルの場所を開く");

    engine.registerEntry("ja_JP", TXT_KEY_MENU_INTERVAL, "{interval} ごとに更新");

    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_NICE, "nice");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_THREADS, "スレッド");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_RUNNING_FOR, "実行時間");
    engine.registerEntry("ja_JP", TXT_KEY_COLUMN_SWAP, "スワップ");
    engine.registerEntry("ja_JP", TXT_KEY_MENU_COLUMN, "{column} 列");

    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_UNIT, "ユニット: {unit}");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_CONTAINER, "コンテナー: {container}");

    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_CONNECTIONS, "接続");
    engine.registerEntry("ja_JP", TXT_KEY_DETAILS_MORE_CONNECTIONS, "他 {count} 件");
    engine.registerEntry("ja_JP", TXT_KEY_CONNECTION_LISTENING, "待ち受け中");
    engine.registerEntry("ja_JP", TXT_KEY_CONNECTION_ESTABLISHED, "確立");
    engine.registerEntry("ja_JP", TXT_KEY_CONNECTION_CONNECTING, "接続中");
    engine.registerEntry("ja_JP", TXT_KEY_CONNECTION_CLOSING, "切断中");

    engine.registerEntry("ja_JP", TXT_KEY_UTILIZATION_SENSORS, "センサー");
    engine.registerEntry("ja_JP", TXT_KEY_GRAPH_HOTTEST, "最高温度");
    engine.registerEntry("ja_JP", TXT_KEY_SENSOR_TEMPERATURE, "温度 {index}");
    engine.registerEntry("ja_JP", TXT_KEY_SENSOR_FAN, "ファン {index}");

    engine.registerEntry("ja_JP", TXT_KEY_SWAP_COMPRESSED, "{name}: {original} を {compressed} に圧縮 ({ratio}×)");

    engine.registerEntry("ja_JP", TXT_KEY_STAT_CYCLES, "サイクル数");

    engine.registerEntry("ja_JP", TXT_KEY_NET_SIGNAL, "信号強度");
}

std::string I18n::localize(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars) {
    return engine.localizeEntry(engineLocale, key, vars);
}

std::string I18n::localize(const std::string& locale, eTextKeys key, const Hyprutils::I18n::translationVarMap& vars) {
    return engine.localizeEntry(locale, key, vars);
}
