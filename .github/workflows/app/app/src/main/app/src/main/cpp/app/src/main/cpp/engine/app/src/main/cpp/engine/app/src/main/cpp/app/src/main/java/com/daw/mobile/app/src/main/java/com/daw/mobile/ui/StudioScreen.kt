package com.daw.mobile.ui

import androidx.compose.foundation.layout.*
import androidx.compose.material3.*
import androidx.compose.runtime.Composable
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp

@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun StudioScreen(
    bpm: Float,
    rtlMs: Float,
    isRecording: Boolean,
    aiFallbackActive: Boolean,
    clean: Float,
    tune: Float,
    body: Float,
    space: Float,
    onToggleRec: () -> Unit,
    onParamChange: (String, Float) -> Unit,
    onRunCalibration: () -> Unit
) {
    Scaffold(
        containerColor = Color(0xFF0E1015),
        topBar = {
            TopAppBar(
                title = {
                    Column {
                        Text("Android DAW", color = Color.White, style = MaterialTheme.typography.titleMedium)
                        Text(
                            text = "${bpm.toInt()} BPM · RTL ${"%.1f".format(rtlMs)} ms" +
                                if (aiFallbackActive) " · DSP Fallback" else " · AI Live",
                            style = MaterialTheme.typography.labelSmall,
                            color = if (aiFallbackActive) Color(0xFFFFB74D) else Color(0xFF80CBC4)
                        )
                    }
                },
                actions = {
                    TextButton(onClick = onRunCalibration) { Text("Calibrate", color = Color.White) }
                },
                colors = TopAppBarDefaults.topAppBarColors(containerColor = Color(0xFF141821))
            )
        }
    ) { padding ->
        Column(
            modifier = Modifier.padding(padding).padding(16.dp).fillMaxSize(),
            verticalArrangement = Arrangement.spacedBy(16.dp)
        ) {
            Card(colors = CardDefaults.cardColors(containerColor = Color(0xFF171B24))) {
                Column(Modifier.padding(16.dp), verticalArrangement = Arrangement.spacedBy(10.dp)) {
                    Text("Vocal One-Tap", color = Color.White, style = MaterialTheme.typography.titleSmall)
                    LabeledSlider("Clean", clean) { onParamChange("clean", it) }
                    LabeledSlider("Tune", tune) { onParamChange("tune", it) }
                    LabeledSlider("Body", body) { onParamChange("body", it) }
                    LabeledSlider("Space", space) { onParamChange("space", it) }
                }
            }

            Spacer(Modifier.weight(1f))

            Button(
                onClick = onToggleRec,
                modifier = Modifier.fillMaxWidth().height(56.dp),
                colors = ButtonDefaults.buttonColors(
                    containerColor = if (isRecording) Color(0xFFE53935) else Color(0xFF26A69A)
                )
            ) {
                Text(if (isRecording) "STOP & AUTO-ALIGN" else "RECORD VOCAL")
            }
        }
    }
}

@Composable
private fun LabeledSlider(label: String, value: Float, onValueChange: (Float) -> Unit) {
    Column {
        Text("$label: ${(value * 100).toInt()}%", color = Color(0xFFCFD8DC), style = MaterialTheme.typography.bodySmall)
        Slider(value = value, onValueChange = onValueChange)
    }
}
