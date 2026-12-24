// Loaded in <head>, so the saved color is in place before the page is drawn.
window.theme = {
    get: () => document.documentElement.dataset.theme,
    set: name => {
        document.documentElement.dataset.theme = name;
        try { localStorage.setItem("theme", name); } catch { /* storage is blocked; the color lasts until reload */ }
    },
    // The code editor cannot read CSS variables, so it gets the values.
    editorColors: () => {
        const style = getComputedStyle(document.documentElement);
        const base = style.colorScheme === "light" ? "vs" : "vs-dark";
        return [base, ...["--card", "--line", "--muted"].map(name => style.getPropertyValue(name).trim())];
    },
};

// BlazorMonaco closes an editor but keeps its entry in this list, so remove it as well.
window.forgetEditor = id => {
    if (window.blazorMonaco) window.blazorMonaco.editors = window.blazorMonaco.editors.filter(e => e.id !== id);
};
try { document.documentElement.dataset.theme = localStorage.getItem("theme") ?? "green"; }
catch { document.documentElement.dataset.theme = "green"; }

// The same colors as the editor, for the read-only header files.
window.colorizeC = text => monaco.editor.colorize(text, "c", { tabSize: 4 });
