// Checks the voice/text parser taken directly from web/index.html.
const fs = require("fs"), assert = require("assert");
const html = fs.readFileSync(__dirname + "/../web/index.html", "utf8");
const src = html.slice(html.indexOf("const WORDS"), html.indexOf("function log("));
const parse = new Function(src + "return parseCommand;")();
const cases = {
  "forward": "forward", "Go.": "forward", "সামনে যাও": "forward", "aage": "forward",
  "go back": "back", "পিছনে যাও": "back", "backwards": "back",
  "turn left": "left", "ডানে যাও": "right", "go right": "right",
  "stop": "stop", "stop going": "stop", "থামো": "stop", "don't go": "stop", "সামনে যেও না": "stop",
  "google": null, "page": null, "hello": null, "": null,
};
for (const [text, want] of Object.entries(cases)) assert.strictEqual(parse(text), want, text);
console.log("voice parser tests passed:", Object.keys(cases).length);
