<div align="center">

<img src="./assets/hero-banner.png" alt="ESP32 Builder - Build on GitHub, flash anywhere" width="100%">

<br>

# ESP32 Builder

### Build on GitHub. Flash Anywhere.

Compile **ESP32-S3 Arduino sketches** directly from your **Android phone** using **GitHub Actions**.<br>
No laptop or desktop IDE required for building.

<br>

![Android](https://img.shields.io/badge/Android-0B1220?style=for-the-badge&logo=android&logoColor=2DD4BF)
![GitHub Actions](https://img.shields.io/badge/GitHub_Actions-0B1220?style=for-the-badge&logo=githubactions&logoColor=3B82F6)
![Arduino CLI](https://img.shields.io/badge/Arduino_CLI-0B1220?style=for-the-badge&logo=arduino&logoColor=2DD4BF)
![ESP32-S3](https://img.shields.io/badge/ESP32--S3-0B1220?style=for-the-badge&logo=espressif&logoColor=8B5CF6)
![Version](https://img.shields.io/badge/Version-1.0-0B1220?style=for-the-badge&labelColor=0B1220&color=3B82F6)

<br>

<a href="./Esp32Builder.apk?raw=true"><img src="https://img.shields.io/badge/%E2%AC%87%EF%B8%8F%20%20DOWNLOAD%20APK-2DD4BF?style=for-the-badge&labelColor=0B1220&color=2DD4BF" alt="Download APK" height="56"></a>
&nbsp;&nbsp;
<a href="#installation-and-setup"><img src="https://img.shields.io/badge/SETUP%20GUIDE-8B5CF6?style=for-the-badge&logo=readthedocs&logoColor=white&labelColor=0B1220&color=8B5CF6" alt="Setup guide" height="56"></a>

<sub>The APK (<code>Esp32Builder.apk</code>) lives in the root of this repository. Tapping the button starts the download directly.</sub>

<br>

[Screenshots](#screenshots) &nbsp;•&nbsp; [Features](#features) &nbsp;•&nbsp; [How It Works](#how-it-works) &nbsp;•&nbsp; [Architecture](#technical-architecture) &nbsp;•&nbsp; [Setup](#installation-and-setup) &nbsp;•&nbsp; [Firmware](#firmware-output) &nbsp;•&nbsp; [Security](#security-and-privacy) &nbsp;•&nbsp; [FAQ](#troubleshooting)

</div>

---

## Screenshots

> Real screens from the app, v1.0.

### 1. Add your sketch

Pick files, upload a ZIP, or paste your code. Nothing to set up on the phone.

<div align="center">
<table>
  <tr>
    <td align="center"><img src="./assets/01-main-interface.png" width="260" alt="Main interface"><br><b>Main interface</b><br><sub>Files, ZIP or Paste</sub></td>
    <td align="center"><img src="./assets/02-paste-code.png" width="260" alt="Paste sketch code dialog"><br><b>Paste code and go</b><br><sub>Added as <code>sketch.ino</code></sub></td>
  </tr>
</table>
</div>

### 2. Connect your own repository

<div align="center">
<table>
  <tr>
    <td align="center"><img src="./assets/03-github-settings.png" width="260" alt="GitHub settings"><br><b>GitHub configuration</b><br><sub>Owner, repo, branch, token</sub></td>
    <td align="center"><img src="./assets/04-backup-restore.png" width="260" alt="Backup and restore"><br><b>Backup and restore</b><br><sub>Encrypted <code>.ebk</code> backup</sub></td>
  </tr>
</table>
</div>

### 3. Build and watch it live

<div align="center">
<table>
  <tr>
    <td align="center"><img src="./assets/05-build-start.png" width="230" alt="Build starting"><br><b>One tap to start</b></td>
    <td align="center"><img src="./assets/06-build-progress.png" width="230" alt="Live build progress"><br><b>Live progress</b></td>
    <td align="center"><img src="./assets/07-step-details.png" width="230" alt="Workflow step details"><br><b>Every step, with timing</b></td>
  </tr>
</table>
</div>

### 4. Firmware output

<div align="center">
<table>
  <tr>
    <td align="center"><img src="./assets/08-firmware-ready.png" width="260" alt="Firmware ready"><br><b>Firmware ready</b><br><sub>Save as / Share</sub></td>
    <td align="center"><img src="./assets/09-saved-downloads.png" width="260" alt="Firmware saved to Downloads"><br><b>Saved on your phone</b><br><sub><code>Downloads/ESPBuilder</code></sub></td>
  </tr>
</table>
</div>

### 5. Error handling

A missing permission or a missing library shows a plain message with a hint. Copy or share the log in one tap.

<div align="center">
<table>
  <tr>
    <td align="center"><img src="./assets/10-error-permission.png" width="260" alt="Permission error"><br><b>Token permission error</b></td>
    <td align="center"><img src="./assets/11-error-build-failed.png" width="260" alt="Build failed with missing library"><br><b>Build failed: missing library</b></td>
  </tr>
</table>
</div>

---

## Features

<table>
  <tr>
    <td width="33%" valign="top">

**Add code your way**<br>
Pick Arduino sketch files, upload ZIP archives, or paste code directly.

</td>
    <td width="33%" valign="top">

**Your own GitHub repo**<br>
Connect your own private repository. Your builds run in your account.

</td>
    <td width="33%" valign="top">

**One-tap cloud build**<br>
Start a GitHub Actions build straight from the app.

</td>
  </tr>
  <tr>
    <td valign="top">

**Live progress**<br>
Progress ring plus the workflow steps as GitHub runs them.

</td>
    <td valign="top">

**Step logs**<br>
Tap any workflow step to see its output. Cancel running builds any time.

</td>
    <td valign="top">

**Firmware downloads**<br>
Download binaries, save them, or share them from the app.

</td>
  </tr>
  <tr>
    <td valign="top">

**Shareable error logs**<br>
Copy or share error logs in one tap.

</td>
    <td valign="top">

**Encrypted backup**<br>
Settings and token are kept in an encrypted backup.

</td>
    <td valign="top">

**Survives reinstall**<br>
Restore your configuration after a reinstall, on the same device with the same app signature.

</td>
  </tr>
</table>

---

## How It Works

<div align="center">

| | Step | What happens |
|:-:|:--|:--|
| **1** | **Add your sketch** | Pick files, upload a ZIP, or paste code |
| **2** | **Configure GitHub** | Enter owner, repository, branch and token once |
| **3** | **Tap Build on GitHub** | The app sends your sketch to your private repo and starts the workflow |
| **4** | **Watch it compile** | Live steps from GitHub Actions, with timing |
| **5** | **Download firmware** | Save or share the generated `.bin` files |
| **6** | **Flash your ESP32-S3** | Merged `.bin` at `0x0`, or app `.bin` by OTA |

</div>

**What you need**

- A private GitHub repository with the build workflow
- A fine-grained token with Contents and Actions access (read and write)
- An ESP32-S3 board (N16R8 setup)
- An Android phone with internet

---

## Technical Architecture

```mermaid
flowchart LR
    A["Android app<br/>(ESP32 Builder)"] -->|"GitHub API"| B["Your private<br/>GitHub repository"]
    B -->|"workflow_dispatch"| C["GitHub Actions<br/>runner"]
    C --> D["Arduino CLI<br/>+ ESP32 Arduino core<br/>+ libraries"]
    D --> E["Firmware binaries"]
    E -->|"Actions artifact"| A
```

| Layer | Role |
|:--|:--|
| **Android app** | Frontend: sketch input, settings, progress, firmware download |
| **GitHub API** | Repository and workflow communication |
| **GitHub Actions** | Cloud compilation, triggered by `workflow_dispatch` |
| **Arduino CLI** | Builds the firmware |
| **ESP32 Arduino core and libraries** | Installed by the workflow during the build |
| **Actions artifacts** | Deliver the firmware back to the app |

### Current target configuration

| Setting | Value |
|:--|:--|
| Board | ESP32-S3 (N16R8) |
| Flash | 16 MB |
| PSRAM | 8 MB (OPI) |
| Partition scheme | `huge_app` (via `partitions.csv`) |
| Toolchain | Arduino CLI on GitHub Actions |

> [!NOTE]
> The workflow is configured for the ESP32-S3 setup above. Other boards are not supported out of the box and would require changes to the workflow configuration.

<details>
<summary><b>Peek at the workflow</b></summary>
<br>
<div align="center">
<img src="./assets/12-workflow-yaml.png" width="720" alt="esp32-build.yml in the repository">
</div>
<br>

The workflow is saved as `.github/workflows/esp32-build.yml`. It is started with a unique `build_id` that the app generates, and the app finds its run by that title.

</details>

---

## Installation and Setup

> [!TIP]
> New to GitHub Actions? Follow the steps in order. It takes a few minutes.

### Step 1. Install the app

[Download `Esp32Builder.apk`](./Esp32Builder.apk?raw=true) from this repository and install it on your Android phone. You may need to allow installs from your browser or file manager.

### Step 2. Prepare your GitHub repository

1. Create a **private** GitHub repository.
2. Copy `esp32-build.yml` into `.github/workflows/` in that repository.
3. Add `partitions.csv` to the repository root.

### Step 3. Create a fine-grained token

1. On GitHub, go to **Settings → Developer settings → Personal access tokens → Fine-grained tokens**.
2. Limit access to your build repository only.
3. Grant these repository permissions:

| Permission | Access |
|:--|:--|
| **Contents** | Read and write |
| **Actions** | Read and write |

### Step 4. Configure the app

1. Open ESP32 Builder and go to **Settings**.
2. Enter your GitHub **owner**, **repository**, **branch** and **token**.
3. Tap **Save settings**. The status chip turns **Ready**.
4. Go to **Build**, add a sketch, and tap **Build on GitHub**.

### Why a private repository?

During a build, your sketch is **temporarily committed** to the repository, then the job files are removed after the build. A private repository keeps your code out of public view while it is there.

---

## Firmware Output

<div align="center">

| File | What it is |
|:--|:--|
| `sketch.ino.bin` | The app binary. Flash at `0x10000` or upload via OTA |
| `bootloader.bin` | Bootloader image |
| `partitions.bin` | Partition table image |
| `merged.bin` | **Full image. Flash at `0x0`** |

</div>

> [!IMPORTANT]
> The **merged** image is intended for flashing at offset **`0x0`** (for example with esptool or a web flasher). The individual files have their own flashing requirements and are mainly useful for OTA or advanced setups.

Firmware files are saved under **`Downloads/ESPBuilder/`** on your phone, and you can also use **Save as** or **Share** from the app.

---

## Security and Privacy

- **GitHub token:** you enter it in the app. After saving, the field shows as saved and hidden.
- **Encrypted backup:** settings and token are kept in an encrypted `.ebk` backup, which only opens on the same device with the same app signature.
- **Private repository:** recommended, because sketches are committed there temporarily.
- **Temporary upload and cleanup:** your sketch is uploaded for the build, and job files are removed from the repository after each build.
- **Use a narrow token:** a fine-grained token limited to one repository with only the permissions above is the safest setup.

> [!WARNING]
> This is a personal project provided as is. No security guarantees are made. Keep your token private and revoke it on GitHub if you think it was exposed.

---

## Troubleshooting

<details>
<summary><b>GitHub permission errors (403)</b></summary>
<br>

Example message: *"Token lacks permission (403). It needs Contents: Read and write and Actions: Read and write on this repository."*

Edit your fine-grained token on GitHub and make sure both **Contents** and **Actions** are set to **Read and write**, and that the token covers the correct repository.

</details>

<details>
<summary><b>Missing workflow file</b></summary>
<br>

Make sure `esp32-build.yml` is at `.github/workflows/esp32-build.yml` on the **branch** you entered in the app settings (for example `main`).

</details>

<details>
<summary><b>Missing Arduino libraries</b></summary>
<br>

A build log such as <code>ArduinoJson.h: No such file or directory</code> means your sketch needs a library the workflow does not install. Add the library to the install step of the workflow, then build again.

</details>

<details>
<summary><b>Build failures</b></summary>
<br>

Open the **Log** tab and tap the failed step to see its output. Use **Copy** or **Share** to send the log to yourself or to someone who can help.

</details>

<details>
<summary><b>Token configuration problems</b></summary>
<br>

Re-check owner, repository and branch spelling in **Settings**, then paste the token again and tap **Save settings**. Leave the token field blank only if you want to keep the saved one.

</details>

<details>
<summary><b>Firmware download issues</b></summary>
<br>

Files are also saved in `Downloads/ESPBuilder/`. If saving fails, try **Save as** to pick a location, or **Share**. In **Settings**, you can also check storage access for backups.

</details>

---

## Credits and Disclaimer

<div align="center">

**ESP32 Builder** &nbsp;|&nbsp; Version 1.0 &nbsp;|&nbsp; An application by **IBMOVS**

<sub>A personal, independent developer project. Parts of the code, debugging and documentation were assisted by AI tools.<br>
Provided as is, without warranty. Always test firmware on your own hardware.</sub>

</div>
