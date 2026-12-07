/// Copyright (c)  2024.5 by 东风破

using System.Runtime.InteropServices;

namespace SherpaOnnx
{
    [StructLayout(LayoutKind.Sequential)]
    public struct OfflineTransducerModelConfig
    {
        public OfflineTransducerModelConfig()
        {
            Encoder = "";
            Decoder = "";
            Joiner = "";
            QnnConfig = new QnnConfig();
        }
        [MarshalAs(UnmanagedType.LPStr)]
        public string Encoder;

        [MarshalAs(UnmanagedType.LPStr)]
        public string Decoder;

        [MarshalAs(UnmanagedType.LPStr)]
        public string Joiner;

        public QnnConfig QnnConfig;
    }

}