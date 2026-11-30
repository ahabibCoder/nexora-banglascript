import * as vscode from 'vscode';
import * as cp from 'child_process';
import * as path from 'path';
import * as fs from 'fs';

let diagnosticCollection: vscode.DiagnosticCollection;
let runStatusBarItem: vscode.StatusBarItem;
let outputChannel: vscode.OutputChannel;

export function activate(context: vscode.ExtensionContext) {
    diagnosticCollection = vscode.languages.createDiagnosticCollection('banglascript');
    outputChannel = vscode.window.createOutputChannel('BanglaScript');
    context.subscriptions.push(diagnosticCollection, outputChannel);

    // Status bar item to run BanglaScript files
    runStatusBarItem = vscode.window.createStatusBarItem(vscode.StatusBarAlignment.Left, 100);
    runStatusBarItem.command = 'banglascript.run';
    runStatusBarItem.text = '$(play) Run BanglaScript';
    runStatusBarItem.tooltip = 'Compile and run active .bs file (Ctrl+Alt+R)';
    context.subscriptions.push(runStatusBarItem);

    // Register Commands
    context.subscriptions.push(
        vscode.commands.registerCommand('banglascript.run', () => runCurrentFile()),
        vscode.commands.registerCommand('banglascript.check', () => checkCurrentFile()),
        vscode.commands.registerCommand('banglascript.compile', () => compileCurrentFile()),
        vscode.commands.registerCommand('banglascript.ast', () => showAST()),
        vscode.commands.registerCommand('banglascript.tac', () => showTAC())
    );

    // Update status bar item and diagnostics on editor switch
    context.subscriptions.push(
        vscode.window.onDidChangeActiveTextEditor(editor => {
            updateStatusBarItem(editor);
            if (editor && isBanglaScriptDocument(editor.document)) {
                runDiagnostics(editor.document, false);
            }
        })
    );

    // Validate on file open
    context.subscriptions.push(
        vscode.workspace.onDidOpenTextDocument(document => {
            if (isBanglaScriptDocument(document)) {
                runDiagnostics(document, false);
            }
        })
    );

    // Validate on file save
    context.subscriptions.push(
        vscode.workspace.onDidSaveTextDocument(document => {
            if (isBanglaScriptDocument(document)) {
                runDiagnostics(document, false);
            }
        })
    );

    // Initial check for active editor
    if (vscode.window.activeTextEditor) {
        updateStatusBarItem(vscode.window.activeTextEditor);
        if (isBanglaScriptDocument(vscode.window.activeTextEditor.document)) {
            runDiagnostics(vscode.window.activeTextEditor.document, false);
        }
    }
}

function isBanglaScriptDocument(document: vscode.TextDocument): boolean {
    return document.languageId === 'banglascript' || document.fileName.toLowerCase().endsWith('.bs');
}

function updateStatusBarItem(editor: vscode.TextEditor | undefined): void {
    if (editor && isBanglaScriptDocument(editor.document)) {
        runStatusBarItem.show();
    } else {
        runStatusBarItem.hide();
    }
}

function isExecutableFile(filePath: string): boolean {
    try {
        return fs.existsSync(filePath) && fs.statSync(filePath).isFile();
    } catch {
        return false;
    }
}

function findInSystemPath(names: string[]): string | null {
    const pathEnv = process.env.PATH || process.env.Path || '';
    const dirs = pathEnv.split(path.delimiter).filter(Boolean);
    for (const dir of dirs) {
        const cleanDir = dir.replace(/^"(.*)"$/, '$1');
        for (const name of names) {
            const candidate = path.join(cleanDir, name);
            if (isExecutableFile(candidate)) {
                return candidate;
            }
        }
    }
    return null;
}

function resolveExecutable(documentPath?: string): { path: string | null; configuredInvalid?: string } {
    const isWin = process.platform === 'win32';
    const exeNames = isWin ? ['banglascript.exe', 'bs.exe'] : ['banglascript', 'bs'];

    const config = vscode.workspace.getConfiguration('banglascript');
    const customSetting = (config.get<string>('executablePath', '') || '').trim();

    // 1. Respect explicit custom path if user explicitly configured one (other than generic aliases)
    if (customSetting && customSetting !== 'banglascript' && customSetting !== 'bs') {
        if (isExecutableFile(customSetting)) {
            return { path: customSetting };
        }
        // Check if custom setting is a command name resolvable in PATH
        const resolvedCustom = findInSystemPath([customSetting]);
        if (resolvedCustom) {
            return { path: resolvedCustom };
        }
        return { path: null, configuredInvalid: customSetting };
    }

    const candidates: string[] = [];

    // 2. Check portable / local layout relative to the open .bs file and ancestor directories (up to 4 levels)
    if (documentPath) {
        let dir = path.dirname(documentPath);
        for (let depth = 0; depth < 4; depth++) {
            for (const name of exeNames) {
                candidates.push(path.join(dir, name));
                candidates.push(path.join(dir, 'bin', name));
                candidates.push(path.join(dir, 'build', 'bin', name));
                candidates.push(path.join(dir, 'build', 'bin', 'Release', name));
            }
            const parent = path.dirname(dir);
            if (parent === dir) break;
            dir = parent;
        }
    }

    // 3. Check open workspace folders (builds & portable / setup distributions)
    const workspaceFolders = vscode.workspace.workspaceFolders;
    if (workspaceFolders) {
        for (const folder of workspaceFolders) {
            const root = folder.uri.fsPath;
            for (const name of exeNames) {
                candidates.push(path.join(root, 'bin', name));
                candidates.push(path.join(root, 'build', 'bin', name));
                candidates.push(path.join(root, 'build', 'bin', 'Release', name));
                candidates.push(path.join(root, 'build-release', 'bin', name));
                candidates.push(path.join(root, 'release', 'BanglaScript-Portable', 'bin', name));
                candidates.push(path.join(root, 'release', 'BanglaScript-Setup', 'bin', name));
            }
        }
    }

    // 4. Standard installation directories (zero manual configuration)
    if (isWin) {
        const localAppData = process.env.LOCALAPPDATA || path.join(process.env.USERPROFILE || '', 'AppData', 'Local');
        const programFiles = process.env.ProgramFiles || 'C:\\Program Files';
        if (localAppData) {
            for (const name of exeNames) {
                candidates.push(path.join(localAppData, 'Programs', 'BanglaScript', name));
                candidates.push(path.join(localAppData, 'Programs', 'BanglaScript', 'bin', name));
                candidates.push(path.join(localAppData, 'Microsoft', 'WindowsApps', name));
            }
        }
        for (const name of exeNames) {
            candidates.push(path.join(programFiles, 'BanglaScript', name));
            candidates.push(path.join(programFiles, 'BanglaScript', 'bin', name));
        }
    } else {
        const home = process.env.HOME || '';
        for (const name of exeNames) {
            candidates.push(path.join('/usr/local/bin', name));
            if (home) candidates.push(path.join(home, '.local', 'bin', name));
            candidates.push(path.join('/usr/bin', name));
        }
    }

    for (const c of candidates) {
        if (isExecutableFile(c)) {
            return { path: c };
        }
    }

    // 5. System PATH lookup
    const inPath = findInSystemPath(exeNames);
    if (inPath) {
        return { path: inPath };
    }

    return { path: null };
}

async function promptCompilerMissing(configuredInvalid?: string): Promise<void> {
    const msg = configuredInvalid
        ? `BanglaScript compiler not found at configured path: "${configuredInvalid}". Clear "banglascript.executablePath" to use auto-discovery or update the path.`
        : 'BanglaScript compiler (banglascript.exe) was not found. Install BanglaScript using install.ps1, add its bin folder to PATH, or set "banglascript.executablePath".';

    const choice = await vscode.window.showErrorMessage(
        msg,
        'Open Settings',
        'View Install Guide'
    );

    if (choice === 'Open Settings') {
        await vscode.commands.executeCommand('workbench.action.openSettings', 'banglascript.executablePath');
    } else if (choice === 'View Install Guide') {
        await vscode.env.openExternal(vscode.Uri.parse('https://github.com/ahabibCoder/nexora-banglascript#readme'));
    }
}

function getActiveBanglaScriptEditor(): vscode.TextEditor | null {
    const editor = vscode.window.activeTextEditor;
    if (!editor) {
        vscode.window.showErrorMessage('No active editor found. Open a .bs file first.');
        return null;
    }
    if (!isBanglaScriptDocument(editor.document)) {
        vscode.window.showWarningMessage('The active file is not a BanglaScript (.bs) file.');
        return null;
    }
    return editor;
}

function buildTerminalCommand(shellPath: string, workDir: string, exePath: string, args: string[]): string {
    const lowerShell = shellPath.toLowerCase();
    const isWin = process.platform === 'win32';

    const psEscape = (s: string) => `'${s.replace(/'/g, "''")}'`;
    const shEscape = (s: string) => `'${s.replace(/'/g, `'\\''`)}'`;
    const cmdEscape = (s: string) => `"${s.replace(/"/g, '\\"')}"`;

    if (lowerShell.includes('powershell') || lowerShell.includes('pwsh') || (isWin && !lowerShell.includes('cmd') && !lowerShell.includes('bash') && !lowerShell.includes('sh'))) {
        const quotedArgs = args.map(psEscape).join(' ');
        return `Set-Location -LiteralPath ${psEscape(workDir)}; & ${psEscape(exePath)} ${quotedArgs}`;
    }

    if (lowerShell.includes('cmd')) {
        const quotedArgs = args.map(cmdEscape).join(' ');
        return `cd /d ${cmdEscape(workDir)} && ${cmdEscape(exePath)} ${quotedArgs}`;
    }

    // bash / zsh / sh / Git Bash
    const quotedArgs = args.map(shEscape).join(' ');
    return `cd ${shEscape(workDir)} && ${shEscape(exePath)} ${quotedArgs}`;
}

function executeInTerminal(exePath: string, args: string[], filePath: string): void {
    const workDir = path.dirname(filePath);
    let terminal = vscode.window.terminals.find(t => t.name === 'BanglaScript');
    if (!terminal) {
        terminal = vscode.window.createTerminal({
            name: 'BanglaScript',
            cwd: workDir
        });
    }
    terminal.show(true);

    const creationOpts = terminal.creationOptions as vscode.TerminalOptions | undefined;
    const shellPath = creationOpts?.shellPath || vscode.env.shell || '';
    const cmd = buildTerminalCommand(shellPath, workDir, exePath, args);
    terminal.sendText(cmd, true);
}

async function runCurrentFile(): Promise<void> {
    const editor = getActiveBanglaScriptEditor();
    if (!editor) return;

    const document = editor.document;
    if (document.isDirty) {
        await document.save();
    }

    const filePath = document.fileName;
    const resolved = resolveExecutable(filePath);
    if (!resolved.path) {
        await promptCompilerMissing(resolved.configuredInvalid);
        return;
    }

    const config = vscode.workspace.getConfiguration('banglascript');
    const runInTerminal = config.get<boolean>('runInTerminal', true);

    if (runInTerminal) {
        executeInTerminal(resolved.path, ['run', filePath], filePath);
    } else {
        outputChannel.show(true);
        outputChannel.appendLine(`> Running ${filePath}`);
        cp.execFile(resolved.path, ['run', filePath], { cwd: path.dirname(filePath) }, (err, stdout, stderr) => {
            if (stdout) outputChannel.appendLine(stdout);
            if (stderr) outputChannel.appendLine(stderr);
            if (err) {
                vscode.window.showErrorMessage(`BanglaScript exited with code ${err.code ?? 1}. See Output panel.`);
            }
        });
    }
}

async function checkCurrentFile(): Promise<void> {
    const editor = getActiveBanglaScriptEditor();
    if (!editor) return;
    if (editor.document.isDirty) {
        await editor.document.save();
    }
    runDiagnostics(editor.document, true);
}

async function compileCurrentFile(): Promise<void> {
    const editor = getActiveBanglaScriptEditor();
    if (!editor) return;
    if (editor.document.isDirty) {
        await editor.document.save();
    }

    const filePath = editor.document.fileName;
    const resolved = resolveExecutable(filePath);
    if (!resolved.path) {
        await promptCompilerMissing(resolved.configuredInvalid);
        return;
    }

    executeInTerminal(resolved.path, ['compile', filePath], filePath);
}

async function showAST(): Promise<void> {
    const editor = getActiveBanglaScriptEditor();
    if (!editor) return;
    if (editor.document.isDirty) {
        await editor.document.save();
    }

    const filePath = editor.document.fileName;
    const resolved = resolveExecutable(filePath);
    if (!resolved.path) {
        await promptCompilerMissing(resolved.configuredInvalid);
        return;
    }

    cp.execFile(resolved.path, ['ast', filePath], { cwd: path.dirname(filePath) }, (err, stdout, stderr) => {
        if (err) {
            const cleanErr = stripAnsi(stderr || stdout || err.message);
            vscode.window.showErrorMessage(`AST Generation Error: ${cleanErr}`);
            return;
        }
        const panel = vscode.window.createWebviewPanel('banglascriptAST', `AST: ${path.basename(filePath)}`, vscode.ViewColumn.Beside, {});
        panel.webview.html = renderWebviewPre(stripAnsi(stdout));
    });
}

async function showTAC(): Promise<void> {
    const editor = getActiveBanglaScriptEditor();
    if (!editor) return;
    if (editor.document.isDirty) {
        await editor.document.save();
    }

    const filePath = editor.document.fileName;
    const resolved = resolveExecutable(filePath);
    if (!resolved.path) {
        await promptCompilerMissing(resolved.configuredInvalid);
        return;
    }

    cp.execFile(resolved.path, ['tac', filePath, '--opt'], { cwd: path.dirname(filePath) }, (err, stdout, stderr) => {
        if (err) {
            const cleanErr = stripAnsi(stderr || stdout || err.message);
            vscode.window.showErrorMessage(`TAC Generation Error: ${cleanErr}`);
            return;
        }
        const panel = vscode.window.createWebviewPanel('banglascriptTAC', `TAC IR: ${path.basename(filePath)}`, vscode.ViewColumn.Beside, {});
        panel.webview.html = renderWebviewPre(stripAnsi(stdout));
    });
}

function runDiagnostics(document: vscode.TextDocument, interactiveFeedback: boolean): void {
    const filePath = document.fileName;
    const resolved = resolveExecutable(filePath);
    if (!resolved.path) {
        if (interactiveFeedback) {
            void promptCompilerMissing(resolved.configuredInvalid);
        }
        return;
    }

    cp.execFile(resolved.path, ['check', filePath], { cwd: path.dirname(filePath) }, (err, stdout, stderr) => {
        const diagnostics: vscode.Diagnostic[] = [];

        if (err) {
            const rawOutput = (stderr || '') + '\n' + (stdout || '');
            const cleanOutput = stripAnsi(rawOutput).replace(/\r/g, '');
            // Parse error lines: <file>:<line>:<col>: (error|warning): <msg>
            const regex = /(?:^|\n)(?:[a-zA-Z]:)?[^:\n]+:(\d+):(\d+):\s*(error|warning):\s*([^\n]+)/g;
            let match: RegExpExecArray | null;
            while ((match = regex.exec(cleanOutput)) !== null) {
                const line = Math.max(0, parseInt(match[1], 10) - 1);
                const col = Math.max(0, parseInt(match[2], 10) - 1);
                const severity = match[3] === 'warning' ? vscode.DiagnosticSeverity.Warning : vscode.DiagnosticSeverity.Error;
                const message = match[4].trim();

                const range = new vscode.Range(line, col, line, col + 10);
                diagnostics.push(new vscode.Diagnostic(range, message, severity));
            }
            diagnosticCollection.set(document.uri, diagnostics);
            if (interactiveFeedback) {
                vscode.window.showErrorMessage(`BanglaScript check failed with ${diagnostics.length || 1} error(s). See Problems panel.`);
            }
        } else {
            diagnosticCollection.delete(document.uri);
            if (interactiveFeedback) {
                vscode.window.showInformationMessage('BanglaScript: Validation successful (0 errors).');
            }
        }
    });
}

function stripAnsi(text: string): string {
    return text.replace(/\x1b\[[0-9;]*[a-zA-Z]/g, '');
}

function renderWebviewPre(content: string): string {
    return `<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8" />
<style>
  body {
    background-color: var(--vscode-editor-background);
    color: var(--vscode-editor-foreground);
    font-family: var(--vscode-editor-font-family, Consolas, monospace);
    font-size: var(--vscode-editor-font-size, 13px);
    padding: 16px;
    margin: 0;
  }
  pre {
    white-space: pre-wrap;
    word-break: break-word;
    line-height: 1.45;
  }
</style>
</head>
<body><pre>${escapeHtml(content)}</pre></body>
</html>`;
}

function escapeHtml(text: string): string {
    return text.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}

export function deactivate() {
    if (diagnosticCollection) {
        diagnosticCollection.clear();
    }
}
