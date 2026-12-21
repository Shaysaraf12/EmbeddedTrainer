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
try { document.documentElement.dataset.theme = localStorage.getItem("theme") ?? "green"; }
catch { document.documentElement.dataset.theme = "green"; }
