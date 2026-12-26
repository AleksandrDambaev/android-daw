package com.daw.mobile

import android.Manifest
import android.content.pm.PackageManager
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.runtime.*
import androidx.core.content.ContextCompat
import com.daw.mobile.ui.StudioScreen
import kotlinx.coroutines.delay
import kotlinx.coroutines.isActive

class MainActivity : ComponentActivity() {
    private val requestAudioPermission =
        registerForActivityResult(ActivityResultContracts.RequestPermission()) { granted ->
            if (granted) NativeEngine.init(48000)
        }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val granted = ContextCompat.checkSelfPermission(
            this, Manifest.permission.RECORD_AUDIO
        ) == PackageManager.PERMISSION_GRANTED

        if (granted) {
            NativeEngine.init(48000)
        } else {
            requestAudioPermission.launch(Manifest.permission.RECORD_AUDIO)
        }

        setContent {
            var isRecording by remember { mutableStateOf(false) }
            var clean by remember { mutableFloatStateOf(0.5f) }
            var tune by remember { mutableFloatStateOf(0.25f) }
            var body by remember { mutableFloatStateOf(0.5f) }
            var space by remember { mutableFloatStateOf(0.2f) }
            var xruns by remember { mutableFloatStateOf(0f) }
            var rtlSamples by remember { mutableFloatStateOf(0f) }

            LaunchedEffect(Unit) {
                while (isActive) {
                    val t = NativeEngine.pollTelemetry()
                    if (t.size >= 3) {
                        xruns = t[1]
                        rtlSamples = t[2]
                    }
                    delay(33L)
                }
            }

            StudioScreen(
                bpm = 128f,
                rtlMs = rtlSamples / 48f,
                isRecording = isRecording,
                aiFallbackActive = xruns > 0f,
                clean = clean,
                tune = tune,
                body = body,
                space = space,
                onToggleRec = {
                    isRecording = !isRecording
                    if (isRecording) NativeEngine.start() else NativeEngine.stop()
                },
                onParamChange = { name, v ->
                    when (name) {
                        "clean" -> { clean = v; NativeEngine.setParam(0, 1, v) }
                        "tune"  -> { tune = v; NativeEngine.setParam(0, 2, v) }
                        "body"  -> { body = v; NativeEngine.setParam(0, 3, v) }
                        "space" -> { space = v; NativeEngine.setParam(0, 4, v) }
                    }
                },
                onRunCalibration = { NativeEngine.setParam(3, 0, 1f) }
            )
        }
    }
}
