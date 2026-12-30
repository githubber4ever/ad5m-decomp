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

class OrcaServer {
public:
    std::string getStatusString();
};

class AppClient {
public:
    std::string getStatusString();
};

// ADDRESS: FIRMWAREEXE 0x001e82d8
// SYMBOL: _ZN10OrcaServer15getStatusStringEv
std::string OrcaServer::getStatusString() {
    if (ErrorDialog::instErrorDialog) {
        return "error";
    }
    std::string status;
    int s = MainWindow::instMainWindow->getMainMachineStatus();
    switch (s) {
    case 5:
        status = "printing";
        break;
    case 7:
        status = "printing";
        break;
    case 6:
        status = "heating";
        break;
    case 16:
        status = "sending";
        break;
    case 8:
        status = "error";
        break;
    case 9:
        status = "cancel";
        break;
    case 10:
        status = "calibrate_doing";
        break;
    case 13:
        status = "completed";
        break;
    case 3:
        status = "pausing";
        break;
    case 4:
        status = "canceling";
        break;
    case 2:
        status = "pause";
        break;
    case 14:
        status = "downloading";
        break;
    case 15:
        status = "cloud_slicing";
        break;
    case 17:
        status = "unzipping";
        break;
    case 1:
        status = "busy";
        break;
    case 0:
    case 11:
    case 12:
        status = "ready";
        break;
    default:
        status = "ready";
        break;
    }
    return status;
}

// ADDRESS: FIRMWAREEXE 0x001b1fe8
// SYMBOL: _ZN9AppClient15getStatusStringEv
std::string AppClient::getStatusString() {
    if (ErrorDialog::instErrorDialog) {
        return "error";
    }
    std::string status;
    int s = MainWindow::instMainWindow->getMainMachineStatus();
    switch (s) {
    case 5:
        status = "printing";
        break;
    case 7:
        status = "printing";
        break;
    case 6:
        status = "heating";
        break;
    case 16:
        status = "sending";
        break;
    case 8:
        status = "error";
        break;
    case 9:
        status = "cancel";
        break;
    case 10:
        status = "calibrate_doing";
        break;
    case 13:
        status = "completed";
        break;
    case 3:
        status = "pausing";
        break;
    case 4:
        status = "canceling";
        break;
    case 2:
        status = "pause";
        break;
    case 14:
        status = "downloading";
        break;
    case 15:
        status = "cloud_slicing";
        break;
    case 17:
        status = "unzipping";
        break;
    case 1:
        status = "busy";
        break;
    case 0:
    case 11:
    case 12:
        status = "ready";
        break;
    default:
        status = "ready";
        break;
    }
    return status;
}
