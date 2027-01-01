#include <stdint.h>
#include <string>

class ErrorDialog {
public:
    static ErrorDialog *instErrorDialog;
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    int getMainMachineStatus();
};

class AppClient {
public:
    std::string getStatusString();
};

class OrcaServer {
public:
    std::string getStatusString();
};

// Draft for 0x001b1fe8 (_ZN9AppClient15getStatusStringEv)
std::string AppClient::getStatusString() {
    if (ErrorDialog::instErrorDialog != NULL) {
        return "error";
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 5:
    case 7: status = "printing"; break;
    default: status = "ready"; break;
    case 6: status = "heating"; break;
    case 16: status = "sending"; break;
    case 8: status = "error"; break;
    case 9: status = "cancel"; break;
    case 10: status = "calibrate_doing"; break;
    case 13: status = "completed"; break;
    case 3: status = "pausing"; break;
    case 4: status = "canceling"; break;
    case 2: status = "pause"; break;
    case 14: status = "downloading"; break;
    case 15: status = "cloud_slicing"; break;
    case 17: status = "unzipping"; break;
    case 1: status = "busy"; break;
    case 0:
    case 11:
    case 12: status = "ready"; break;
    }
    return status;
}

// Draft for 0x001e82d8 (_ZN10OrcaServer15getStatusStringEv)
std::string OrcaServer::getStatusString() {
    if (ErrorDialog::instErrorDialog != NULL) {
        return "error";
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 5:
    case 7: status = "printing"; break;
    default: status = "ready"; break;
    case 6: status = "heating"; break;
    case 16: status = "sending"; break;
    case 8: status = "error"; break;
    case 9: status = "cancel"; break;
    case 10: status = "calibrate_doing"; break;
    case 13: status = "completed"; break;
    case 3: status = "pausing"; break;
    case 4: status = "canceling"; break;
    case 2: status = "pause"; break;
    case 14: status = "downloading"; break;
    case 15: status = "cloud_slicing"; break;
    case 17: status = "unzipping"; break;
    case 1: status = "busy"; break;
    case 0:
    case 11:
    case 12: status = "ready"; break;
    }
    return status;
}
