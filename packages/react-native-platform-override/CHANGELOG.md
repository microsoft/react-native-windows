# Change Log - react-native-platform-override

<!-- This log was last generated on Sat, 12 Dec 2026 02:54:20 GMT and should not be manually modified. -->

<!-- Start content -->

## 0.0.0-canary.1026

Sat, 12 Dec 2026 02:54:20 GMT

### Changes

- Force checkout of fetched React Native versions over stale files in the override cache (223556219+Copilot@users.noreply.github.com)
- Include root and workspace override manifests when validating or upgrading from a workspace root (223556219+Copilot@users.noreply.github.com)
- Update minimatch to ^11.0.9 (vmorozov@microsoft.com)
- Increase the timeout for local Git checkout regression tests on Windows CI. (anuagra@microsoft.com)
- Support directory-relative exclusion globs for directory copy overrides across creation, validation, hashing, and upgrades (223556219+Copilot@users.noreply.github.com)
- Bump @react-native-windows/package-utils to v0.0.0-canary.101

## 0.0.0-canary.1025

Wed, 04 Nov 2026 19:50:01 GMT

### Changes

- Remove @react-native-windows/fs and use Node's built-in fs (vmorozov@microsoft.com)
- Bump @react-native-windows/package-utils to v0.0.0-canary.100

## 0.0.0-canary.1024

Thu, 29 Oct 2026 05:31:44 GMT

### Changes

- Integrate RN nightly 0.88.0-nightly-20260805-f2188610c (Aug 5th)
- Update simple-git to include fixed unsafe-operation and editor guards. (anuagra@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.73
- Bump @react-native-windows/package-utils to v0.0.0-canary.99

## 0.0.0-canary.1023

Mon, 20 Jul 2026 21:19:50 GMT

### Changes

- Update GitHub org from facebook/react-native to react/react-native (anuagra@microsoft.com)
- Enable core.longpaths in override scratch repo to fix validate-overrides on Windows for deeply-nested upstream paths (email not defined)

## 0.0.0-canary.1022

Tue, 07 Apr 2026 05:29:55 GMT

### Changes

- Move to yarn 4 (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.72
- Bump @react-native-windows/package-utils to v0.0.0-canary.98

## 0.0.0-canary.1021

Wed, 25 Mar 2026 02:08:12 GMT

### Changes

- Integrate 0.84.0-nightly-20251212-dd390dbbe (66076509+vineethkuttan@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.71
- Bump @react-native-windows/package-utils to v0.0.0-canary.97

## 0.0.0-canary.1020

Sat, 07 Mar 2026 04:06:59 GMT

### Changes

- refactor: replace depcheck with knip (PHILLIPS71@users.noreply.github.com)

## 0.0.0-canary.1019

Tue, 13 Jan 2026 13:00:14 GMT

### Changes

- integrate 0.82.0-nightly-20250902-9731e8ebc (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1018

Tue, 30 Dec 2025 06:39:30 GMT

### Changes

- Use experimental WinAppSDK (66076509+vineethkuttan@users.noreply.github.com)

## 0.0.0-canary.1017

Thu, 25 Dec 2025 06:39:17 GMT

### Changes

- Bump Jsi Version to 21 (66076509+vineethkuttan@users.noreply.github.com)

## 0.0.0-canary.1016

Wed, 03 Dec 2025 06:40:45 GMT

### Changes

- Use 0.0.0-canary.1015 version for public NPM packages (vmorozov@microsoft.com)

## 1.9.61

Mon, 17 Nov 2025 06:42:06 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.70
- Bump @react-native-windows/package-utils to v0.0.0-canary.96
- Bump @rnw-scripts/just-task to v2.3.58

## 1.9.60

Wed, 12 Nov 2025 21:00:47 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.69
- Bump @react-native-windows/package-utils to v0.0.0-canary.95
- Bump @rnw-scripts/eslint-config to v1.2.38
- Bump @rnw-scripts/just-task to v2.3.57

## 1.9.59

Tue, 07 Oct 2025 05:27:28 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.68
- Bump @react-native-windows/package-utils to v0.0.0-canary.94
- Bump @rnw-scripts/just-task to v2.3.56

## 1.9.58

Fri, 19 Sep 2025 05:29:13 GMT

### Patches

- fix (74712637+iamAbhi-916@users.noreply.github.com)

## 1.9.57

Sat, 23 Aug 2025 05:30:45 GMT

### Patches

- Upgrade to node22 (10109130+sharath2727@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.67
- Bump @react-native-windows/package-utils to v0.0.0-canary.93
- Bump @rnw-scripts/eslint-config to v1.2.37
- Bump @rnw-scripts/jest-unittest-config to v1.5.12
- Bump @rnw-scripts/just-task to v2.3.55
- Bump @rnw-scripts/ts-config to v2.0.6

## 1.9.56

Thu, 17 Jul 2025 05:27:01 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.66
- Bump @react-native-windows/package-utils to v0.0.0-canary.92
- Bump @rnw-scripts/just-task to v2.3.54

## 1.9.55

Fri, 30 May 2025 05:24:58 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.65
- Bump @react-native-windows/package-utils to v0.0.0-canary.91
- Bump @rnw-scripts/eslint-config to v1.2.36
- Bump @rnw-scripts/just-task to v2.3.53

## 1.9.54

Tue, 13 May 2025 21:05:07 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.64
- Bump @react-native-windows/package-utils to v0.0.0-canary.90
- Bump @rnw-scripts/eslint-config to v1.2.35
- Bump @rnw-scripts/just-task to v2.3.52

## 1.9.53

Thu, 08 May 2025 05:23:33 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.63
- Bump @react-native-windows/package-utils to v0.0.0-canary.89
- Bump @rnw-scripts/eslint-config to v1.2.34
- Bump @rnw-scripts/just-task to v2.3.51

## 1.9.52

Wed, 02 Apr 2025 05:22:08 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.62
- Bump @react-native-windows/package-utils to v0.0.0-canary.88
- Bump @rnw-scripts/eslint-config to v1.2.33
- Bump @rnw-scripts/just-task to v2.3.50

## 1.9.51

Sat, 11 Jan 2025 06:30:40 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.61
- Bump @react-native-windows/package-utils to v0.0.0-canary.87
- Bump @rnw-scripts/eslint-config to v1.2.32
- Bump @rnw-scripts/just-task to v2.3.49

## 1.9.50

Fri, 10 Jan 2025 06:23:19 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.60
- Bump @react-native-windows/package-utils to v0.0.0-canary.86
- Bump @rnw-scripts/eslint-config to v1.2.31
- Bump @rnw-scripts/just-task to v2.3.48

## 1.9.49

Sat, 19 Oct 2024 05:29:44 GMT

### Patches

- Fix repo linting with prettier (jthysell@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.59
- Bump @react-native-windows/package-utils to v0.0.0-canary.85
- Bump @rnw-scripts/eslint-config to v1.2.30
- Bump @rnw-scripts/just-task to v2.3.47

## 1.9.48

Mon, 07 Oct 2024 19:54:24 GMT

### Patches

- integrate RN nightly 0.77.0-nightly-20240921-1747f57c6 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.58
- Bump @react-native-windows/package-utils to v0.0.0-canary.84
- Bump @rnw-scripts/eslint-config to v1.2.29
- Bump @rnw-scripts/jest-unittest-config to v1.5.11
- Bump @rnw-scripts/just-task to v2.3.46

## 1.9.46

Thu, 26 Sep 2024 17:38:25 GMT

### Patches

- RN Integration 9/9 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.56
- Bump @react-native-windows/package-utils to v0.0.0-canary.82
- Bump @rnw-scripts/eslint-config to v1.2.27
- Bump @rnw-scripts/jest-unittest-config to v1.5.9
- Bump @rnw-scripts/just-task to v2.3.44

## 1.9.45

Thu, 08 Aug 2024 05:16:49 GMT

### Patches

- Integrate 7/1 (jthysell@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.55
- Bump @react-native-windows/package-utils to v0.0.0-canary.81
- Bump @rnw-scripts/eslint-config to v1.2.26
- Bump @rnw-scripts/just-task to v2.3.43

## 1.9.44

Wed, 24 Jul 2024 05:24:33 GMT

### Patches

- integrate 0.75.0-nightly-20240618-5df5ed1a8 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.54
- Bump @react-native-windows/package-utils to v0.0.0-canary.80
- Bump @rnw-scripts/eslint-config to v1.2.25
- Bump @rnw-scripts/just-task to v2.3.42

## 1.9.43

Wed, 10 Jul 2024 05:15:30 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.53
- Bump @react-native-windows/package-utils to v0.0.0-canary.79
- Bump @rnw-scripts/eslint-config to v1.2.24
- Bump @rnw-scripts/just-task to v2.3.41

## 1.9.42

Fri, 21 Jun 2024 05:17:50 GMT

### Patches

- SFI: Component Governance fixes 6/19/24 (jthysell@microsoft.com)

## 1.9.41

Wed, 12 Jun 2024 05:16:24 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.52
- Bump @react-native-windows/package-utils to v0.0.0-canary.78
- Bump @rnw-scripts/eslint-config to v1.2.23
- Bump @rnw-scripts/just-task to v2.3.40

## 1.9.40

Sat, 08 Jun 2024 05:17:57 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.51
- Bump @react-native-windows/package-utils to v0.0.0-canary.77
- Bump @rnw-scripts/eslint-config to v1.2.22
- Bump @rnw-scripts/just-task to v2.3.39

## 1.9.39

Wed, 05 Jun 2024 05:18:11 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.50
- Bump @react-native-windows/package-utils to v0.0.0-canary.76
- Bump @rnw-scripts/just-task to v2.3.38

## 1.9.38

Tue, 04 Jun 2024 05:18:35 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.49
- Bump @react-native-windows/package-utils to v0.0.0-canary.75
- Bump @rnw-scripts/eslint-config to v1.2.21
- Bump @rnw-scripts/just-task to v2.3.37

## 1.9.37

Sat, 01 Jun 2024 05:21:31 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.48
- Bump @react-native-windows/package-utils to v0.0.0-canary.74
- Bump @rnw-scripts/eslint-config to v1.2.20
- Bump @rnw-scripts/just-task to v2.3.36

## 1.9.36

Thu, 30 May 2024 05:18:26 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.47
- Bump @react-native-windows/package-utils to v0.0.0-canary.73
- Bump @rnw-scripts/eslint-config to v1.2.19
- Bump @rnw-scripts/just-task to v2.3.35

## 1.9.35

Thu, 23 May 2024 05:17:50 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.46
- Bump @react-native-windows/package-utils to v0.0.0-canary.72
- Bump @rnw-scripts/eslint-config to v1.2.18
- Bump @rnw-scripts/just-task to v2.3.34

## 1.9.34

Wed, 22 May 2024 05:18:18 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.45
- Bump @react-native-windows/package-utils to v0.0.0-canary.71
- Bump @rnw-scripts/eslint-config to v1.2.17
- Bump @rnw-scripts/just-task to v2.3.33

## 1.9.33

Wed, 15 May 2024 05:14:54 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.44
- Bump @react-native-windows/package-utils to v0.0.0-canary.70
- Bump @rnw-scripts/eslint-config to v1.2.16
- Bump @rnw-scripts/just-task to v2.3.32

## 1.9.32

Sat, 11 May 2024 05:18:30 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.43
- Bump @react-native-windows/package-utils to v0.0.0-canary.69
- Bump @rnw-scripts/eslint-config to v1.2.15
- Bump @rnw-scripts/just-task to v2.3.31

## 1.9.31

Thu, 09 May 2024 05:18:44 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.42
- Bump @react-native-windows/package-utils to v0.0.0-canary.68
- Bump @rnw-scripts/eslint-config to v1.2.14
- Bump @rnw-scripts/just-task to v2.3.30

## 1.9.30

Fri, 26 Apr 2024 05:16:48 GMT

### Patches

- CodeQL fixes (email not defined)

## 1.9.29

Thu, 25 Apr 2024 20:12:44 GMT

### Patches

- Fix bad version bump (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.41
- Bump @react-native-windows/package-utils to v0.0.0-canary.67
- Bump @rnw-scripts/eslint-config to v1.2.13
- Bump @rnw-scripts/just-task to v2.3.29

## 1.9.27

Wed, 10 Apr 2024 05:18:19 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.40
- Bump @react-native-windows/package-utils to v0.0.0-canary.66
- Bump @rnw-scripts/eslint-config to v1.2.11
- Bump @rnw-scripts/just-task to v2.3.27

## 1.9.26

Sat, 30 Mar 2024 05:18:04 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.39
- Bump @react-native-windows/package-utils to v0.0.0-canary.65
- Bump @rnw-scripts/eslint-config to v1.2.10
- Bump @rnw-scripts/just-task to v2.3.26

## 1.9.25

Sat, 23 Mar 2024 05:17:01 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.38
- Bump @react-native-windows/package-utils to v0.0.0-canary.64
- Bump @rnw-scripts/eslint-config to v1.2.9
- Bump @rnw-scripts/just-task to v2.3.25

## 1.9.24

Thu, 07 Mar 2024 06:16:48 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.37
- Bump @react-native-windows/package-utils to v0.0.0-canary.63
- Bump @rnw-scripts/eslint-config to v1.2.8
- Bump @rnw-scripts/just-task to v2.3.24

## 1.9.23

Fri, 01 Mar 2024 06:18:16 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.36
- Bump @react-native-windows/package-utils to v0.0.0-canary.62
- Bump @rnw-scripts/eslint-config to v1.2.7
- Bump @rnw-scripts/just-task to v2.3.23

## 1.9.22

Tue, 27 Feb 2024 06:18:05 GMT

### Patches

- Update rn-integrate script to more aggressively update align dependencies (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.35
- Bump @react-native-windows/package-utils to v0.0.0-canary.61
- Bump @rnw-scripts/eslint-config to v1.2.6
- Bump @rnw-scripts/jest-unittest-config to v1.5.8
- Bump @rnw-scripts/just-task to v2.3.22

## 1.9.21

Sat, 24 Feb 2024 06:17:17 GMT

### Patches

- Migrate src directory to src-win (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.34
- Bump @react-native-windows/package-utils to v0.0.0-canary.60
- Bump @rnw-scripts/just-task to v2.3.21

## 1.9.20

Thu, 15 Feb 2024 06:18:15 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.33
- Bump @react-native-windows/package-utils to v0.0.0-canary.59
- Bump @rnw-scripts/just-task to v2.3.20

## 1.9.19

Wed, 14 Feb 2024 06:16:55 GMT

### Patches

- Bump Babel Versions (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.32
- Bump @react-native-windows/package-utils to v0.0.0-canary.58
- Bump @rnw-scripts/eslint-config to v1.2.5
- Bump @rnw-scripts/jest-unittest-config to v1.5.7
- Bump @rnw-scripts/just-task to v2.3.19

## 1.9.18

Fri, 09 Feb 2024 21:11:18 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.31
- Bump @react-native-windows/package-utils to v0.0.0-canary.57

## 1.9.17

Sat, 21 Oct 2023 05:16:09 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.30
- Bump @react-native-windows/package-utils to v0.0.0-canary.56
- Bump @rnw-scripts/eslint-config to v1.2.4
- Bump @rnw-scripts/just-task to v2.3.18

## 1.9.16

Thu, 12 Oct 2023 05:15:54 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.29
- Bump @react-native-windows/package-utils to v0.0.0-canary.55
- Bump @rnw-scripts/eslint-config to v1.2.3
- Bump @rnw-scripts/just-task to v2.3.17

## 1.9.15

Wed, 20 Sep 2023 05:17:49 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.28
- Bump @react-native-windows/package-utils to v0.0.0-canary.54
- Bump @rnw-scripts/just-task to v2.3.16

## 1.9.14

Fri, 28 Jul 2023 05:14:53 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.27
- Bump @react-native-windows/package-utils to v0.0.0-canary.53
- Bump @rnw-scripts/just-task to v2.3.15

## 1.9.13

Wed, 26 Jul 2023 05:15:46 GMT

### Patches

- Remove upstream react-native flow typings from repo (jthysell@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.26
- Bump @react-native-windows/package-utils to v0.0.0-canary.52
- Bump @rnw-scripts/just-task to v2.3.14

## 1.9.12

Fri, 14 Jul 2023 05:17:08 GMT

### Patches

- integration 6/28 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.25
- Bump @react-native-windows/package-utils to v0.0.0-canary.51
- Bump @rnw-scripts/eslint-config to v1.2.2
- Bump @rnw-scripts/jest-unittest-config to v1.5.6
- Bump @rnw-scripts/just-task to v2.3.13
- Bump @rnw-scripts/ts-config to v2.0.5

## 1.9.11

Sat, 01 Jul 2023 05:14:42 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.24
- Bump @react-native-windows/package-utils to v0.0.0-canary.50
- Bump @rnw-scripts/eslint-config to v1.2.1
- Bump @rnw-scripts/just-task to v2.3.12

## 1.9.10

Tue, 13 Jun 2023 05:15:41 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.23
- Bump @react-native-windows/package-utils to v0.0.0-canary.49
- Bump @rnw-scripts/eslint-config to v1.2.0

## 1.9.9

Wed, 07 Jun 2023 05:16:11 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.22
- Bump @react-native-windows/package-utils to v0.0.0-canary.48
- Bump @rnw-scripts/jest-unittest-config to v1.5.5
- Bump @rnw-scripts/just-task to v2.3.11

## 1.9.8

Tue, 06 Jun 2023 19:06:46 GMT

### Patches

- integrate RN nightly 5/19/23 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.21
- Bump @react-native-windows/package-utils to v0.0.0-canary.47
- Bump @rnw-scripts/jest-unittest-config to v1.5.4
- Bump @rnw-scripts/just-task to v2.3.10

## 1.9.7

Tue, 16 May 2023 05:16:30 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.20
- Bump @react-native-windows/package-utils to v0.0.0-canary.46
- Bump @rnw-scripts/jest-unittest-config to v1.5.3
- Bump @rnw-scripts/just-task to v2.3.9

## 1.9.6

Mon, 08 May 2023 17:41:05 GMT

### Patches

- Fix typos and add `cspell` configuration (jthysell@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.19
- Bump @react-native-windows/package-utils to v0.0.0-canary.45
- Bump @rnw-scripts/just-task to v2.3.8

## 1.9.5

Tue, 25 Apr 2023 05:17:02 GMT

### Patches

- Update Node to 16 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.18
- Bump @react-native-windows/package-utils to v0.0.0-canary.44
- Bump @rnw-scripts/eslint-config to v1.1.16
- Bump @rnw-scripts/jest-unittest-config to v1.5.2
- Bump @rnw-scripts/just-task to v2.3.7
- Bump @rnw-scripts/ts-config to v2.0.4

## 1.9.4

Tue, 21 Mar 2023 21:21:55 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.17
- Bump @react-native-windows/package-utils to v0.0.0-canary.43
- Bump @rnw-scripts/jest-unittest-config to v1.5.1
- Bump @rnw-scripts/just-task to v2.3.6

## 1.9.3

Thu, 02 Mar 2023 06:14:23 GMT

### Patches

- Merge branch 'YajurG-8875' of https://github.com/YajurG/react-native-windows into YajurG-8875 (email not defined)
- Bump @react-native-windows/fs to v0.0.0-canary.16
- Bump @react-native-windows/package-utils to v0.0.0-canary.42

## 1.9.2

Sat, 25 Feb 2023 06:13:36 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.15
- Bump @react-native-windows/package-utils to v0.0.0-canary.41

## 1.9.1

Thu, 09 Feb 2023 06:16:44 GMT

### Patches

- Bump typescript version (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.14
- Bump @react-native-windows/package-utils to v0.0.0-canary.40

## 1.9.0

Wed, 11 Jan 2023 06:15:30 GMT

### Minor changes

- integrate 12/2/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.13
- Bump @react-native-windows/package-utils to v0.0.0-canary.39
- Bump @rnw-scripts/jest-unittest-config to v1.5.0
- Bump @rnw-scripts/just-task to v2.3.5

## 1.8.5

Tue, 13 Dec 2022 06:15:26 GMT

### Patches

- Standardize on the repository field in package.json (dannyvv@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.12
- Bump @react-native-windows/package-utils to v0.0.0-canary.38
- Bump @rnw-scripts/eslint-config to v1.1.15
- Bump @rnw-scripts/jest-unittest-config to v1.4.3
- Bump @rnw-scripts/just-task to v2.3.4
- Bump @rnw-scripts/ts-config to v2.0.3

## 1.8.4

Sat, 10 Dec 2022 06:15:31 GMT

### Patches

- Remove work around for broken Utilities import in core (30809111+acoates-ms@users.noreply.github.com)

## 1.8.3

Fri, 02 Dec 2022 06:19:04 GMT

### Patches

- Integrate 10/10 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.11
- Bump @react-native-windows/package-utils to v0.0.0-canary.37
- Bump @rnw-scripts/jest-unittest-config to v1.4.2
- Bump @rnw-scripts/just-task to v2.3.3

## 1.8.2

Wed, 16 Nov 2022 06:16:01 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.10
- Bump @react-native-windows/package-utils to v0.0.0-canary.36
- Bump @rnw-scripts/just-task to v2.3.2

## 1.8.1

Sat, 12 Nov 2022 06:17:23 GMT

### Patches

- Integrate 10/10 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.9
- Bump @react-native-windows/package-utils to v0.0.0-canary.35
- Bump @rnw-scripts/jest-unittest-config to v1.4.1
- Bump @rnw-scripts/just-task to v2.3.1

## 1.8.0

Thu, 10 Nov 2022 06:17:11 GMT

### Minor changes

- integration 9/26/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.8
- Bump @react-native-windows/package-utils to v0.0.0-canary.34
- Bump @rnw-scripts/jest-unittest-config to v1.4.0
- Bump @rnw-scripts/just-task to v2.3.0

## 1.7.1

Sat, 15 Oct 2022 05:11:59 GMT

### Patches

- Integrate 8/12 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.7
- Bump @react-native-windows/package-utils to v0.0.0-canary.33

## 1.7.0

Wed, 05 Oct 2022 05:13:45 GMT

### Minor changes

- integrate 7/29/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.6
- Bump @react-native-windows/package-utils to v0.0.0-canary.32
- Bump @rnw-scripts/eslint-config to v1.1.14
- Bump @rnw-scripts/jest-unittest-config to v1.3.0
- Bump @rnw-scripts/just-task to v2.2.6

## 1.6.14

Sat, 24 Sep 2022 05:11:51 GMT

### Patches

- Consolidate JavaScript HTTP module specifications (julio.rocha@microsoft.com)

## 1.6.13

Sat, 04 Jun 2022 05:10:05 GMT

### Patches

- Bump @react-native-windows/fs to v0.0.0-canary.5
- Bump @react-native-windows/package-utils to v0.0.0-canary.31
- Bump @rnw-scripts/jest-unittest-config to v1.2.8
- Bump @rnw-scripts/just-task to v2.2.5

## 1.6.12

Thu, 12 May 2022 05:09:46 GMT

### Patches

- Build/dependency fixes (ngerlem@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.4
- Bump @react-native-windows/package-utils to v0.0.0-canary.30
- Bump @rnw-scripts/eslint-config to v1.1.13
- Bump @rnw-scripts/jest-unittest-config to v1.2.7
- Bump @rnw-scripts/just-task to v2.2.4

## 1.6.11

Wed, 27 Apr 2022 05:10:22 GMT

### Patches

- Integrate 4/15 Test (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.3
- Bump @react-native-windows/package-utils to v0.0.0-canary.29
- Bump @rnw-scripts/eslint-config to v1.1.12

## 1.6.10

Thu, 21 Apr 2022 05:09:33 GMT

### Patches

- CG: Update async to resolve CVE-2021-43138 (jthysell@microsoft.com)

## 1.6.9

Tue, 12 Apr 2022 05:10:39 GMT

### Patches

- Fix Overrides (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v0.0.0-canary.2
- Bump @react-native-windows/package-utils to v0.0.0-canary.28

## 1.6.8

Tue, 05 Apr 2022 05:10:13 GMT

### Patches

- Security: Update simple-git dependency to 3.3.0 (jthysell@microsoft.com)

## 1.6.7

Fri, 01 Apr 2022 05:09:57 GMT

### Patches

- Fix publish after promotion to preview (ngerlem@microsoft.com)
- Bump @react-native-windows/fs to v0.0.0-canary.1
- Bump @react-native-windows/package-utils to v0.0.0-canary.27

## 1.6.6

Sun, 13 Feb 2022 06:08:34 GMT

### Patches

- Bump @react-native-windows/package-utils to v0.0.0-canary.26

## 1.6.5

Wed, 09 Feb 2022 06:09:38 GMT

### Patches

- Bump minimum Node version to 14 (jthysell@microsoft.com)
- Bump @react-native-windows/fs to v1.0.2
- Bump @react-native-windows/package-utils to v0.0.0-canary.25
- Bump @rnw-scripts/eslint-config to v1.1.11
- Bump @rnw-scripts/jest-unittest-config to v1.2.6
- Bump @rnw-scripts/just-task to v2.2.3
- Bump @rnw-scripts/ts-config to v2.0.2

## 1.6.4

Sat, 29 Jan 2022 06:08:59 GMT

### Patches

- CG: Upgrade to node-fetch@^2.6.7 (30809111+acoates-ms@users.noreply.github.com)

## 1.6.3

Wed, 26 Jan 2022 06:08:34 GMT

### Patches

- Fix integration by tag of newer RN Builds (ngerlem@microsoft.com)

## 1.6.2

Fri, 03 Dec 2021 06:12:08 GMT

### Patches

- Integrate 11/11 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/fs to v1.0.1
- Bump @react-native-windows/package-utils to v0.0.0-canary.24
- Bump @rnw-scripts/eslint-config to v1.1.10
- Bump @rnw-scripts/jest-unittest-config to v1.2.5
- Bump @rnw-scripts/just-task to v2.2.2

## 1.6.1

Thu, 18 Nov 2021 06:11:19 GMT

### Patches

- Use '@react-native-windows/fs' (ngerlem@microsoft.com)
- Bump @react-native-windows/fs to v1.0.0
- Bump @react-native-windows/package-utils to v0.0.0-canary.23
- Bump @rnw-scripts/eslint-config to v1.1.9

## 1.6.0

Tue, 26 Oct 2021 05:06:56 GMT

### Minor changes

- Use New RN Nightly Scheme in Scripts (ngerlem@microsoft.com)

## 1.6.0

Tue, 26 Oct 2021 05:06:25 GMT

### Minor changes

- Use New RN Nightly Scheme in Scripts (ngerlem@microsoft.com)

## 1.5.1

Thu, 21 Oct 2021 05:08:01 GMT

### Patches

- Update to typescript 4 (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/package-utils to v0.0.0-canary.22

## 1.5.0

Wed, 06 Oct 2021 05:07:05 GMT

### Minor changes

- Teach integration tooling about new nightly pattern (ngerlem@microsoft.com)

## 1.4.18

Wed, 08 Sep 2021 05:08:53 GMT

### Patches

- Set consistent node requirements on our packages (ngerlem@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.21 (ngerlem@microsoft.com)

## 1.4.17

Fri, 11 Jun 2021 05:08:55 GMT

### Patches

- Bump @rnw-scripts/just-task to v2.2.0 (ngerlem@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.20 (ngerlem@microsoft.com)

## 1.4.16

Wed, 09 Jun 2021 05:10:07 GMT

### Patches

- Integrate May 19th (igklemen@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.19 (igklemen@microsoft.com)

## 1.4.15

Thu, 03 Jun 2021 05:09:47 GMT

### Patches

- Enable esModuleInterop Repo Wide (ngerlem@microsoft.com)
- Check for missing dependencies during lint (ngerlem@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.18 (ngerlem@microsoft.com)

## 1.4.14

Fri, 21 May 2021 05:17:18 GMT

### Patches

- Integrate Apr 28 (base of 0.65) Nightly RN Build (ngerlem@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.17 (ngerlem@microsoft.com)

## 1.4.13

Thu, 04 Mar 2021 05:05:53 GMT

### Patches

- Update yargs version used and patch y18n version 4.0.0 to 4.0.1 as used by detox of transitive dependencies to address https://cve.mitre.org/cgi-bin/cvename.cgi?name=CVE-2020-7774 (dannyvv@microsoft.com)

## 1.4.12

Thu, 11 Feb 2021 05:08:29 GMT

### Patches

- Bump @rnw-scripts/just-task to v2.1.0 (ngerlem@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.16 (ngerlem@microsoft.com)

## 1.4.11

Tue, 09 Feb 2021 05:07:37 GMT

### Patches

- Bump just-scripts from 1.3.2 to 1.3.3 (dannyvv@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.15 (dannyvv@microsoft.com)

## 1.4.10

Thu, 28 Jan 2021 05:06:47 GMT

### Patches

- Leverage default config support in Just library and factor out common tasks (dannyvv@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.14 (dannyvv@microsoft.com)

## 1.4.9

Wed, 27 Jan 2021 05:06:36 GMT

### Patches

- Show TS Stack Traces on Uncaught CLI Exception (ngerlem@microsoft.com)

## 1.4.8

Tue, 26 Jan 2021 05:06:39 GMT

### Patches

- Update @types package versions in package.json from dependabot updates to yarn.lock (dannyvv@microsoft.com)

### Changes

- Bump @react-native-windows/package-utils to v0.0.0-canary.13 (dannyvv@microsoft.com)

## 0.4.7

Fri, 15 Jan 2021 05:07:01 GMT

### Patches

- Update code to new packages for isUtf8 and yargs (canli@microsoft.com)

## 0.4.6

Wed, 06 Jan 2021 05:06:51 GMT

### Patches

- Move some packages from @rnw-scripts to @react-native-windows (ngerlem@microsoft.com)

## 0.4.5

Fri, 18 Dec 2020 19:23:58 GMT

### Patches

- Fix missing dependency / race condition in package.json (dannyvv@microsoft.com)

## 0.4.4

Tue, 08 Dec 2020 03:20:37 GMT

### Patches

- Use whitespace insensitive compare for indentical override detection (ngerlem@microsoft.com)
- Bump yargs to 15.4.1 (ngerlem@microsoft.com)

## 0.4.3

Tue, 24 Nov 2020 05:08:17 GMT

### Patches

- Add more eslint rules (ngerlem@microsoft.com)

## 0.4.1

Thu, 29 Oct 2020 05:05:49 GMT

### Patches

- Better Override Validation Messages When Errors Exist in Multiple Packages (ngerlem@microsoft.com)

## 0.4.0

Wed, 21 Oct 2020 05:05:24 GMT

### Minor changes

- Allow Multiple Manifests in Monorepos (ngerlem@microsoft.com)
- Drop Issue Requirement from Override Manifest Schema Validation (ngerlem@microsoft.com)

## 0.3.3

Sat, 03 Oct 2020 05:04:45 GMT

### Patches

- Allow Default baseVersion in Override Manfests (ngerlem@microsoft.com)
- Add command to diff overrides (ngerlem@microsoft.com)

## 0.3.2

Fri, 02 Oct 2020 05:05:22 GMT

### Patches

- Add some extra error handling to GitReactFileRepository (ngerlem@microsoft.com)

## 0.3.1

Thu, 01 Oct 2020 05:08:11 GMT

### Patches

- ESLint Fixup (ngerlem@microsoft.com)
- Fix applying patches when case is mismatched (ngerlem@microsoft.com)

## 0.3.0

Wed, 30 Sep 2020 05:06:49 GMT

### Minor changes

- macOS Support (nick@nickgerleman.com)

## 0.2.8

Thu, 24 Sep 2020 05:06:21 GMT

### Patches

- Ignore filemode for Scratch Repository (ngerlem@microsoft.com)

## 0.2.7

Tue, 22 Sep 2020 04:46:10 GMT

### Patches

- Fix react-native-platform-override CLI (ngerlem@microsoft.com)

## 0.2.6

Mon, 21 Sep 2020 05:06:22 GMT

### Patches

- Fixup eslint config (ngerlem@microsoft.com)

## 0.2.5

Mon, 14 Sep 2020 22:03:37 GMT

### Patches

- Reconcile package versions (ngerlem@microsoft.com)

## 0.2.4

Sat, 12 Sep 2020 05:08:52 GMT

### Patches

- Start Sharing Test Configuration Between Node Projects (ngerlem@microsoft.com)

## 0.2.3

Wed, 09 Sep 2020 05:06:35 GMT

### Patches

- Enable @typescript-eslint/no-floating-promises (ngerlem@microsoft.com)

## 0.2.1

Tue, 14 Jul 2020 05:05:25 GMT

### Patches

- Add Validation That Patch/Derived Overrides Aren't Identical to Their Originals (ngerlem@microsoft.com)

## 0.2.0

Sat, 11 Jul 2020 05:09:38 GMT

### Minor changes

- Improve Override Upgrade Performance (ngerlem@microsoft.com)
- Support Directory Copy Overrides (ngerlem@microsoft.com)

## 0.1.1

Wed, 08 Jul 2020 01:27:37 GMT

### Patches

- Normalize override manifests to unix paths (ngerlem@microsoft.com)

## 0.1.0

Mon, 06 Jul 2020 23:11:46 GMT

### Minor changes

- Add Support for Binary Overrides to react-native-platform-override (ngerlem@microsoft.com)

### Patches

- Create a Programmatic API for react-native-platform-override (ngerlem@microsoft.com)

## 0.0.8

Wed, 01 Jul 2020 05:06:19 GMT

### Patches

- Share eslint and Typescript configs across packages (ngerlem@microsoft.com)

## 0.0.7

Sat, 27 Jun 2020 03:29:52 GMT

### Patches

- Convert Repo Scripts To Published TypeScript Packages (ngerlem@microsoft.com)

## 0.0.6

Fri, 26 Jun 2020 23:59:27 GMT

### Patches

- Upgrade React Native to 3/22 Nightly Build (ngerlem@microsoft.com)

## 0.0.5

Fri, 26 Jun 2020 20:17:03 GMT

### Patches

- Ensure lib-commonjs is packaged into react-native-platform-override (ngerlem@microsoft.com)

## 0.0.4

Sat, 06 Jun 2020 00:05:20 GMT

### Patches

- Revise Architecture of react-native-platform-override (ngerlem@microsoft.com)

## 0.0.3

Tue, 02 Jun 2020 00:07:29 GMT

### Patches

- Allow Override Tooling to Use Nightly Builds (ngerlem@microsoft.com)

## 0.0.2

Tue, 26 May 2020 00:06:43 GMT

### Patches

- Rename override-tools to react-native-platform-override (ngerlem@microsoft.com)
