package com.daw.mobile

object NativeEngine {
    init {
        System.loadLibrary("daw_engine")
    }

    external fun init(sampleRate: Int)
    external fun start()
    external fun stop()
    external fun setParam(cmdType: Int, nodeId: Int, value: Float)
    external fun pollTelemetry(): FloatArray
}
