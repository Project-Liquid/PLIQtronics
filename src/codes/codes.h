// defines the codes for errors and statuses
// (written by hand)
// general formula (dewey-decimal-system-like):
//
// 0-99         general function status
// 100-199      redline errors
// 200-299      sensor statuses
// 300-399      timeout/runtime error
// 400-499      user input error

class Status{
    private:
        int statuscode;
    public:
        void setStatus(int status);
        int  getStatus();
        void printStatusln(Stream& serial);
        void printStatus(Stream& serial);
};

// enum that defines all the codes
// this should continuously update as time goes on
//

enum codes {
    // 0-99         general function status
    ERR         = 0,
    OK          = 1,
    // 100-199      redline errors
    GEN_REDLINE_ERROR = 100,
    // 200-299      sensor statuses
    SENS_OK = 200,
    SENS_NO_RESPOND = 201, // sensor is dead
    SENS_MALICIOUS  = 202, // sensor is active but sending bad data
    SENS_UNUSED     = 203,
    // 300-399      timeout/runtime error
    // these are ranked by severity
    //
    TIMEOUT_GEN     = 300,
    TIMEOUT_LOOP    = 301,
    TIMEOUT_REDLINE = 302,
    TIMEOUT_SENSOR  = 320,
    TIMEOUT_VENT    = 330,
    TIMEOUT_MBV     = 340,
    // 400-499      user input error
    USERIN_OK       = 400,
    USERIN_UNRECOG  = 401,
    USERIN_NRECEIVE = 402,
    USERIN_ABORTCMD = 403
};
