/// Copyright (c)  2026  Xiaomi Corporation

using System.Runtime.InteropServices;

// Configuration of the Qualcomm QNN backend. It is used only if the
// provider is "qnn".
namespace SherpaOnnx
{
    [StructLayout(LayoutKind.Sequential)]
    public struct QnnConfig
    {
        public QnnConfig()
        {
            BackendLib = "";
            ContextBinary = "";
            SystemLib = "";
            HtpPerfMode = 0;
        }

        // Path to the backend library, e.g., /some/path/to/libQnnHtp.so
        [MarshalAs(UnmanagedType.LPStr)]
        public string BackendLib;

        // Path to a context binary. If it exists, SystemLib must also be set.
        // If it does not exist, the context binary is saved to this path.
        [MarshalAs(UnmanagedType.LPStr)]
        public string ContextBinary;

        // Path to libQnnSystem.so. Needed only if ContextBinary exists.
        [MarshalAs(UnmanagedType.LPStr)]
        public string SystemLib;

        // Non-zero to pin the Qualcomm HTP to its maximum clocks.
        public int HtpPerfMode;
    }
}
