<?xml version="1.0" encoding="utf-8"?>
<!--
  heat.exe -t transform for the Windows MSIs (scripts/windows-build-msi.ps1).

  installers/windows.wxs authors notepatra.exe itself, in the MainExecutable
  component (file associations, shell verbs, PATH and the shortcuts' target
  hang off it). heat harvests the whole bundle directory, so without this
  transform notepatra.exe is in two components and light fails ICE30 ("installed
  ... by two different components"), as it did for the v0.1.136 MSIs.

  Drops the harvested Component whose File is exactly
  $(var.SourceDir)\notepatra.exe (the bundle root, not a same-named file in a
  subfolder) and the ComponentRef that points at it, so the ComponentGroup has
  no dangling reference. Everything else is copied unchanged. It also matches
  heat's raw SourceDir\notepatra.exe, in case -var is applied after -t.
  windows-build-msi.ps1 fails the build if the exe is still harvested.
-->
<xsl:stylesheet version="1.0"
                xmlns:xsl="http://www.w3.org/1999/XSL/Transform"
                xmlns:wix="http://schemas.microsoft.com/wix/2006/wi"
                xmlns="http://schemas.microsoft.com/wix/2006/wi"
                exclude-result-prefixes="wix">

  <xsl:output method="xml" indent="yes" encoding="utf-8" />

  <xsl:key name="main-exe"
           match="wix:Component[wix:File[@Source = '$(var.SourceDir)\notepatra.exe'
                                         or @Source = 'SourceDir\notepatra.exe']]"
           use="@Id" />

  <xsl:template match="@* | node()">
    <xsl:copy>
      <xsl:apply-templates select="@* | node()" />
    </xsl:copy>
  </xsl:template>

  <xsl:template match="wix:Component[key('main-exe', @Id)]" />
  <xsl:template match="wix:ComponentRef[key('main-exe', @Id)]" />

</xsl:stylesheet>
