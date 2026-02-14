import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    width: 920
    height: 620
    visible: true
    title: "vkrestor"

    Material.theme: Material.Dark
    Material.accent: Material.Cyan

    DropArea {
        anchors.fill: parent
        onDropped: function(drop) {
            if (drop.hasUrls && drop.urls.length > 0) {
                inputPath.text = drop.urls[0].toString().replace("file://", "")
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 14

        Label {
            text: "Vulkan CodeFormer + SwinIR"
            font.pixelSize: 24
            Layout.fillWidth: true
        }

        Label {
            text: "Drop an image anywhere, then run enhancement."
            opacity: 0.8
            Layout.fillWidth: true
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            Label { text: "Input"; width: 60 }
            TextField {
                id: inputPath
                Layout.fillWidth: true
                placeholderText: "/path/to/input.png"
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            Label { text: "Output"; width: 60 }
            TextField {
                id: outputPath
                Layout.fillWidth: true
                placeholderText: "/path/to/output.png"
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 20

            Label { text: "Model" }
            ComboBox {
                id: modelCombo
                model: appController.modelNames
                Layout.preferredWidth: 220
            }

            CheckBox {
                id: vulkanBox
                text: "Use Vulkan"
                checked: appController.vulkanAvailable ? true : false
                enabled: appController.vulkanAvailable
            }

            ComboBox {
                id: gpuCombo
                model: appController.gpuNames
                Layout.preferredWidth: 180
                enabled: appController.vulkanAvailable && appController.gpuNames.length > 0
                visible: appController.vulkanAvailable && appController.gpuNames.length > 0
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 16
            Label { text: "CodeFormer fidelity" }
            Slider {
                id: fidelitySlider
                Layout.fillWidth: true
                from: 0.0
                to: 1.0
                value: 0.5
            }
            Label { text: Number(fidelitySlider.value).toFixed(2) }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10
            Button {
                text: "Run Enhancement"
                enabled: inputPath.text.length > 0 && outputPath.text.length > 0 && modelCombo.currentText.length > 0
                onClicked: appController.runEnhance(inputPath.text, outputPath.text, modelCombo.currentText, vulkanBox.checked, gpuCombo.currentIndex >= 0 ? gpuCombo.currentIndex : 0, fidelitySlider.value)
            }
            Label {
                text: appController.status
                Layout.fillWidth: true
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 10
            color: "#1D1D1D"
            border.color: "#333333"

            Text {
                anchors.centerIn: parent
                text: "Status: " + appController.status
                opacity: 0.75
            }
        }
    }
}
