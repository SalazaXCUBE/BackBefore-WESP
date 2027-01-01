
# BackBefore-WESP

**Windows Kernel Research | Process Management | Kernel Internals**

BackBefore-WESP is an experimental Windows kernel-mode research project focused on exploring Windows process management, kernel callbacks, and internal process structures.

The project involves low-level experimentation with Windows kernel mechanisms, particularly process notification callbacks and process lifecycle handling.

The goal is to better understand how Windows manages processes internally and explore how kernel-level mechanisms can be used to inspect and manipulate process-related state.

## Research Focus

- **Process Notification Callbacks** – Exploring process creation and termination notifications.
- **EPROCESS Internals** – Studying Windows process structures and their associated kernel data.
- **Process Lifecycle** – Investigating how Windows handles process creation and termination.
- **Kernel-Level Manipulation** – Experimenting with process-related structures and state transitions.
- **Windows Internals** – Understanding the interaction between documented kernel APIs and internal implementation details.

DebugView captures process creation and termination events, including image paths, command-line information, and cases where creation information is unavailable during termination callbacks.
  <img width="1280" height="720" alt="image" src="https://github.com/user-attachments/assets/d2a90ae8-7beb-4adc-8367-f2be622317d5" />
  <img width="1280" height="720" alt="image" src="https://github.com/user-attachments/assets/2268b4ac-52f3-427b-a200-bf2d75b2fab3" />



## Project Structure

```text
BackBefore-WESP/
│
├── PatchTOP-G/
│   └── Kernel driver source files
│
├── PatchTOP-G.sln
│
└── README.md
```

## Requirements

- Windows x64
- Visual Studio 2022
- Windows Driver Kit (WDK)
- Windows SDK
- A Windows test environment (preferably a virtual machine)

## Building

1. Clone the repository:

   ```bash
   git clone https://github.com/SalazaXCUBE/BackBefore-WESP.git
   ```

2. Open `PatchTOP-G.sln` in Visual Studio.

3. Select the `x64` platform.

4. Select the appropriate build configuration.

5. Build the solution.

## Testing

Kernel-mode experiments should be performed in an isolated Windows virtual machine.

Recommended precautions:

- Use VM snapshots before testing.
- Enable kernel debugging when necessary.
- Avoid testing experimental drivers on production systems.
- Be aware that incorrect kernel memory manipulation can cause system crashes (BSOD).

## Disclaimer


It is experimental software, not intended for production use. Kernel-level operations can destabilize the operating system or result in data loss.


